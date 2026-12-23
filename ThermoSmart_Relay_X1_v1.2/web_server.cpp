#include "web_server.h"
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <Update.h>
#include <WiFi.h>

#include "config.h"
#include "buzzer.h"
#include "data_store.h"
#include "web_main_page.h"
#include "web_stats_page.h"
#include "web_logs_page.h"

extern Preferences preferences;
extern float currentTemp, currentHum;
extern float autoTarget, hysteresis, dayTemp, nightTemp;
extern String dayStart, nightStart, currentMode;
extern bool manualRelay, relayState;
extern bool sensorFault;
extern uint8_t sensorReadFailures;
extern String adminPassword;
extern bool apModeActive;
extern bool buzzerEnabled;
extern volatile bool pendingSaveSettings;

extern bool pendingWifiConnect;
extern String pendingWifiSsid;
extern String pendingWifiPass;
extern unsigned long wifiConnectAtMs;

extern void saveAllSettings();
extern float getCurrentTarget();
extern String getCurrentPeriod();
extern void factoryReset();

static AsyncWebServer server(80);
static bool pendingReboot = false;
static bool pendingFactoryReset = false;
static unsigned long rebootAtMs = 0;

static bool checkBasicAuth(AsyncWebServerRequest* r) {
    if (!r->authenticate("admin", adminPassword.c_str())) {
        r->requestAuthentication("ThermoSmart");
        return false;
    }
    return true;
}

static void sendHtmlNoCache(AsyncWebServerRequest* r, const char* html) {
    AsyncWebServerResponse* resp = r->beginResponse_P(200, "text/html; charset=utf-8", html);
    resp->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    resp->addHeader("Connection", "close");
    r->send(resp);
}

void initAsyncWebServer() {
    DefaultHeaders::Instance().addHeader("Connection", "close");

    server.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        sendHtmlNoCache(r, MAIN_PAGE);
    });

    server.on("/stats", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        sendHtmlNoCache(r, STATS_PAGE);
    });

    server.on("/logs", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        sendHtmlNoCache(r, LOGS_PAGE);
    });

    server.on("/api/state", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;

        StaticJsonDocument<512> doc;
        doc["temp"] = roundf(currentTemp * 10.0f) / 10.0f;
        doc["hum"] = roundf(currentHum);
        doc["currentTarget"] = getCurrentTarget();
        doc["mode"] = currentMode;
        doc["period"] = getCurrentPeriod();
        doc["relay"] = relayState;
        doc["manualRelay"] = manualRelay;
        doc["sensorFault"] = sensorFault;
        doc["sensorReadFailures"] = sensorReadFailures;
        doc["autoTarget"] = autoTarget;
        doc["dayTemp"] = dayTemp;
        doc["nightTemp"] = nightTemp;
        doc["dayStart"] = dayStart;
        doc["nightStart"] = nightStart;
        doc["hysteresis"] = hysteresis;
        doc["uptime"] = millis() / 1000;
        doc["heap"] = ESP.getFreeHeap();

        String out;
        serializeJson(doc, out);
        r->send(200, "application/json", out);
    });

    server.on("/api/set", HTTP_POST, [](AsyncWebServerRequest* r) {}, NULL,
        [](AsyncWebServerRequest* r, uint8_t* data, size_t len, size_t index, size_t total) {
            if (!checkBasicAuth(r)) return;
            if (index + len != total) return;

            StaticJsonDocument<256> doc;
            if (deserializeJson(doc, data, len)) {
                r->send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
                return;
            }

            bool saved = false;
            if (doc.containsKey("mode")) {
                String val = doc["mode"].as<String>();
                if (val == "auto" || val == "daynight" || val == "manual") {
                    currentMode = val;
                    if (buzzerEnabled) buzzerDoubleClick();
                    saved = true;
                    LOG_INFO("Режим: %s", val.c_str());
                }
            }
            if (doc.containsKey("autoTarget")) {
                float val = doc["autoTarget"].as<float>();
                if (val >= MIN_TEMP && val <= MAX_TEMP) {
                    autoTarget = val;
                    if (buzzerEnabled) buzzerClick();
                    saved = true;
                }
            }
            if (doc.containsKey("hysteresis")) {
                float val = doc["hysteresis"].as<float>();
                if (val >= MIN_HYSTERESIS && val <= MAX_HYSTERESIS) {
                    hysteresis = val;
                    saved = true;
                }
            }
            if (doc.containsKey("dayTemp")) {
                float val = doc["dayTemp"].as<float>();
                if (val >= MIN_TEMP && val <= MAX_TEMP) {
                    dayTemp = val;
                    if (buzzerEnabled) buzzerClick();
                    saved = true;
                }
            }
            if (doc.containsKey("nightTemp")) {
                float val = doc["nightTemp"].as<float>();
                if (val >= MIN_TEMP && val <= MAX_TEMP) {
                    nightTemp = val;
                    if (buzzerEnabled) buzzerClick();
                    saved = true;
                }
            }
            if (doc.containsKey("dayStart")) {
                String val = doc["dayStart"].as<String>();
                if (val.length() == 5 && val[2] == ':') { dayStart = val; saved = true; }
            }
            if (doc.containsKey("nightStart")) {
                String val = doc["nightStart"].as<String>();
                if (val.length() == 5 && val[2] == ':') { nightStart = val; saved = true; }
            }
            if (doc.containsKey("manualRelay")) {
                manualRelay = doc["manualRelay"].as<bool>();
                saved = true;
                LOG_INFO("Ручное реле: %s", manualRelay ? "ВКЛ" : "ВЫКЛ");
            }

            if (saved) pendingSaveSettings = true;
            r->send(200, "application/json", saved ? "{\"status\":\"ok\",\"saved\":true}" : "{\"status\":\"ok\",\"saved\":false}");
        }
    );

    server.on("/api/buzzer", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        r->send(200, "application/json", buzzerEnabled ? "{\"enabled\":true}" : "{\"enabled\":false}");
    });

    server.on("/api/buzzer", HTTP_POST, [](AsyncWebServerRequest* r) {}, NULL,
        [](AsyncWebServerRequest* r, uint8_t* data, size_t len, size_t index, size_t total) {
            if (!checkBasicAuth(r)) return;
            if (index + len != total) return;
            StaticJsonDocument<64> doc;
            if (deserializeJson(doc, data, len) == DeserializationError::Ok && doc.containsKey("enabled")) {
                buzzerEnabled = doc["enabled"].as<bool>();
                pendingSaveSettings = true;
                LOG_INFO("Звук: %s", buzzerEnabled ? "ВКЛ" : "ВЫКЛ");
                r->send(200, "application/json", "{\"status\":\"ok\"}");
                return;
            }
            r->send(400, "application/json", "{\"error\":\"Bad request\"}");
        }
    );

    server.on("/change-password", HTTP_POST, [](AsyncWebServerRequest* r) {}, NULL,
        [](AsyncWebServerRequest* r, uint8_t* data, size_t len, size_t index, size_t total) {
            if (!checkBasicAuth(r)) return;
            if (index + len != total) return;
            StaticJsonDocument<256> doc;
            if (deserializeJson(doc, data, len)) {
                r->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Invalid JSON\"}");
                return;
            }
            String oldP = doc["old"] | "";
            String newP = doc["new"] | "";
            if (oldP != adminPassword) {
                r->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Неверный текущий пароль\"}");
                return;
            }
            if (newP.length() < 4) {
                r->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Минимум 4 символа\"}");
                return;
            }
            adminPassword = newP;
            pendingSaveSettings = true;
            LOG_INFO("Пароль администратора изменён");
            r->send(200, "application/json", "{\"status\":\"ok\"}");
        }
    );

    server.on("/api/wifi/status", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        if (apModeActive) {
            r->send(200, "application/json", "{\"status\":\"ap\",\"ssid\":\"" + String(AP_SSID) + "\",\"ip\":\"" + WiFi.softAPIP().toString() + "\"}");
        } else if (WiFi.status() == WL_CONNECTED) {
            r->send(200, "application/json", "{\"status\":\"connected\",\"ssid\":\"" + WiFi.SSID() + "\",\"ip\":\"" + WiFi.localIP().toString() + "\"}");
        } else {
            r->send(200, "application/json", "{\"status\":\"disconnected\"}");
        }
    });

    server.on("/api/wifi/scan", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        int n = WiFi.scanComplete();
        if (n == -2) {
            WiFi.scanNetworks(true);
            r->send(200, "application/json", "{\"scanning\":true,\"networks\":[]}");
            return;
        } else if (n == -1) {
            r->send(200, "application/json", "{\"scanning\":true,\"networks\":[]}");
            return;
        }

        DynamicJsonDocument doc(2048);
        doc["scanning"] = false;
        JsonArray networks = doc.createNestedArray("networks");
        for (int i = 0; i < n; i++) {
            JsonObject net = networks.createNestedObject();
            net["ssid"] = WiFi.SSID(i);
            net["rssi"] = WiFi.RSSI(i);
        }
        WiFi.scanDelete();

        String json;
        serializeJson(doc, json);
        r->send(200, "application/json", json);
    });

    server.on("/api/wifi/connect", HTTP_POST, [](AsyncWebServerRequest* r) {}, NULL,
        [](AsyncWebServerRequest* r, uint8_t* data, size_t len, size_t index, size_t total) {
            if (!checkBasicAuth(r)) return;
            if (index + len != total) return;
            StaticJsonDocument<256> doc;
            if (deserializeJson(doc, data, len)) {
                r->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Invalid JSON\"}");
                return;
            }
            String ssid = doc["ssid"] | "";
            if (ssid.isEmpty()) {
                r->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Укажите SSID\"}");
                return;
            }
            pendingWifiSsid = ssid;
            pendingWifiPass = doc["password"] | "";
            wifiConnectAtMs = millis() + 600;
            pendingWifiConnect = true;
            LOG_INFO("Сохранение новой сети Wi-Fi: %s", ssid.c_str());
            r->send(200, "application/json", "{\"status\":\"ok\"}");
        }
    );

    server.on("/api/stats", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        int days = r->hasParam("days") ? r->getParam("days")->value().toInt() : 7;
        days = constrain(days, 1, 30);
        r->send(200, "application/json", getStatsJson(days));
    });

    server.on("/api/clear-stats", HTTP_POST, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        clearStats();
        LOG_INFO("Статистика очищена");
        r->send(200, "application/json", "{\"status\":\"ok\"}");
    });

    server.on("/api/logs", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        r->send(200, "text/plain; charset=utf-8", getLogsText());
    });

    server.on("/api/logs/info", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        String resp = "{\"size\":" + String(getLogsSize()) + ",\"entries\":" + String(getLogsCount()) + "}";
        r->send(200, "application/json", resp);
    });

    server.on("/api/logs/clear", HTTP_POST, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        clearLogs();
        r->send(200, "application/json", "{\"status\":\"ok\"}");
    });

    server.on("/update", HTTP_POST,
        [](AsyncWebServerRequest* r) {
            if (!checkBasicAuth(r)) return;
            if (!Update.hasError()) {
                r->send(200, "text/plain", "OK");
                pendingReboot = true;
                rebootAtMs = millis() + 1000;
            } else {
                r->send(500, "text/plain", "Update failed: " + String(Update.getError()));
            }
        },
        [](AsyncWebServerRequest* r, String filename, size_t index, uint8_t* data, size_t len, bool final) {
            if (!checkBasicAuth(r)) return;
            if (!index) {
                LOG_INFO("OTA: Начало обновления (%s)", filename.c_str());
                if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
                    LOG_ERROR("OTA: Ошибка старта (%u)", Update.getError());
                }
            }
            if (Update.isRunning()) {
                if (Update.write(data, len) != len) {
                    LOG_ERROR("OTA: Ошибка записи (%u)", Update.getError());
                }
                if (final) {
                    if (Update.end(true)) LOG_INFO("OTA: Прошивка успешно записана");
                    else LOG_ERROR("OTA: Ошибка завершения (%u)", Update.getError());
                }
            }
        }
    );

    server.on("/restart", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        LOG_INFO("Перезагрузка по запросу");
        r->send(200, "text/plain", "Restarting...");
        pendingReboot = true;
        rebootAtMs = millis() + 500;
    });

    server.on("/factory-reset", HTTP_GET, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        r->send(200, "text/plain", "Factory reset...");
        pendingFactoryReset = true;
        rebootAtMs = millis() + 500;
    });

    server.on("/reset-wifi", HTTP_POST, [](AsyncWebServerRequest* r) {
        if (!checkBasicAuth(r)) return;
        LOG_WARN("Сброс настроек Wi-Fi");
        preferences.begin("wifi", false); preferences.clear(); preferences.end();
        r->send(200, "application/json", "{\"status\":\"ok\"}");
        pendingReboot = true;
        rebootAtMs = millis() + 500;
    });

    server.onNotFound([](AsyncWebServerRequest* r) {
        if (apModeActive) {
            r->redirect("http://" + WiFi.softAPIP().toString() + "/");
            return;
        }
        if (!checkBasicAuth(r)) return;
        r->send(404, "text/plain", "Not found");
    });

    server.begin();
    LOG_INFO("AsyncWebServer запущен (HTTP Basic Auth, логин: admin)");
}

void webServerLoop() {
    if (pendingReboot && millis() >= rebootAtMs) {
        pendingReboot = false;
        if (pendingSaveSettings) {
            pendingSaveSettings = false;
            saveAllSettings();
        }
        dataStoreSaveBackup();
        ESP.restart();
    }
    if (pendingFactoryReset && millis() >= rebootAtMs) {
        pendingFactoryReset = false;
        factoryReset();
    }
}
