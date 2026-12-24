#include <WiFi.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <time.h>
#include <esp_task_wdt.h>
#include <esp_wifi.h>
#include <lwip/etharp.h>
#include <lwip/netif.h>
#include <lwip/tcpip.h>

#include "config.h"
#include "buzzer.h"
#include "data_store.h"
#include "web_server.h"

DNSServer dnsServer;
Preferences preferences;

// ========== Глобальные переменные ==========
float currentTemp = 22.5f;
float currentHum = 55.0f;
float autoTarget = DEFAULT_AUTO_TARGET;
float hysteresis = DEFAULT_HYSTERESIS;
float dayTemp = DEFAULT_DAY_TEMP;
float nightTemp = DEFAULT_NIGHT_TEMP;
String dayStart = DEFAULT_DAY_START;
String nightStart = DEFAULT_NIGHT_START;
String currentMode = DEFAULT_MODE;
bool manualRelay = false;
bool relayState = false;
bool sensorFault = false;
uint8_t sensorReadFailures = 0;
unsigned long nextSensorAlarmAt = 0;
String adminPassword = DEFAULT_PASSWORD;
unsigned long lastWiFiCheck = 0;
uint8_t wifiReconnectFails = 0;
unsigned long lastSensorRead = 0;
unsigned long buttonPressStart = 0;
bool apModeActive = false;
unsigned long lastMemCheck = 0;
bool buzzerEnabled = true;

// Отложенная запись настроек во Flash из loopTask (вместо async_tcp)
volatile bool pendingSaveSettings = false;

// Неблокирующее переподключение Wi-Fi из веб-интерфейса
bool pendingWifiConnect = false;
String pendingWifiSsid = "";
String pendingWifiPass = "";
unsigned long wifiConnectAtMs = 0;

// Обслуживание радиомодуля и ARP-присутствия
static bool wifiPsConfigured = false;
static unsigned long lastGratuitousArpMs = 0;

// Флаги событий Wi-Fi для безопасной записи в журнал из loop()
static volatile bool evWifiDiscPending = false;
static volatile uint8_t evWifiDiscReason = 0;
static volatile bool evWifiGotIpPending = false;
static unsigned long lastDiagLogMs = 0;

static void sendGratuitousArpCb(void* arg) {
    (void)arg;
    if (netif_default != nullptr) {
        etharp_gratuitous(netif_default);
    }
}

// ========== SHTC3 ==========
static uint8_t shtc3Crc8(const uint8_t* data, size_t len) {
    uint8_t crc = 0xFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; b++) crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : (crc << 1);
    }
    return crc;
}

static bool readSHTC3(float &temp, float &hum) {
    Wire.beginTransmission(SHTC3_ADDR);
    Wire.write(0x35); Wire.write(0x17);
    if (Wire.endTransmission() != 0) return false;
    delay(1);

    Wire.beginTransmission(SHTC3_ADDR);
    Wire.write(0x78); Wire.write(0x66);
    if (Wire.endTransmission() != 0) return false;
    delay(12);

    uint8_t m[6];
    if (Wire.requestFrom(SHTC3_ADDR, 6) == 6) {
        for (uint8_t i = 0; i < 6; i++) m[i] = Wire.read();
        Wire.beginTransmission(SHTC3_ADDR);
        Wire.write(0xB0); Wire.write(0x98);
        Wire.endTransmission();

        if (shtc3Crc8(m, 2) != m[2] || shtc3Crc8(m + 3, 2) != m[5]) return false;

        uint16_t tRaw = ((uint16_t)m[0] << 8) | m[1];
        uint16_t hRaw = ((uint16_t)m[3] << 8) | m[4];
        temp = -45.0f + 175.0f * (tRaw / 65535.0f) + TEMP_CALIBRATION;
        hum  = constrain(100.0f * (hRaw / 65535.0f) + HUM_CALIBRATION, 0.0f, 100.0f);
        return true;
    }
    return false;
}

bool readSensors() {
    float t, h;
    if (readSHTC3(t, h)) {
        currentTemp = t;
        currentHum = h;
        sensorReadFailures = 0;
        if (sensorFault) {
            sensorFault = false;
            nextSensorAlarmAt = 0;
            LOG_INFO("Датчик SHTC3 восстановлен");
        }
        return true;
    }
    if (sensorReadFailures < SENSOR_FAILURE_THRESHOLD) sensorReadFailures++;
    if (!sensorFault && sensorReadFailures >= SENSOR_FAILURE_THRESHOLD) {
        sensorFault = true;
        nextSensorAlarmAt = 0;
        LOG_ERROR("Ошибка датчика SHTC3 (%u сбоев)", sensorReadFailures);
    }
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(100000);
    return false;
}

// ========== Настройки ==========
void loadSettings() {
    preferences.begin("thermostat", true);
    currentMode   = preferences.getString("mode", DEFAULT_MODE);
    autoTarget    = constrain(preferences.getFloat("autoTarget", DEFAULT_AUTO_TARGET), MIN_TEMP, MAX_TEMP);
    hysteresis    = constrain(preferences.getFloat("hysteresis", DEFAULT_HYSTERESIS), MIN_HYSTERESIS, MAX_HYSTERESIS);
    dayTemp       = constrain(preferences.getFloat("dayTemp", DEFAULT_DAY_TEMP), MIN_TEMP, MAX_TEMP);
    nightTemp     = constrain(preferences.getFloat("nightTemp", DEFAULT_NIGHT_TEMP), MIN_TEMP, MAX_TEMP);
    dayStart      = preferences.getString("dayStart", DEFAULT_DAY_START);
    nightStart    = preferences.getString("nightStart", DEFAULT_NIGHT_START);
    manualRelay   = preferences.getBool("manualRelay", false);
    adminPassword = preferences.getString("admin_password", DEFAULT_PASSWORD);
    buzzerEnabled = preferences.getBool("buzzerEnabled", true);
    preferences.end();
}

void saveAllSettings() {
    preferences.begin("thermostat", false);
    preferences.putString("mode", currentMode);
    preferences.putFloat("autoTarget", autoTarget);
    preferences.putFloat("hysteresis", hysteresis);
    preferences.putFloat("dayTemp", dayTemp);
    preferences.putFloat("nightTemp", nightTemp);
    preferences.putString("dayStart", dayStart);
    preferences.putString("nightStart", nightStart);
    preferences.putBool("manualRelay", manualRelay);
    preferences.putString("admin_password", adminPassword);
    preferences.putBool("buzzerEnabled", buzzerEnabled);
    preferences.end();
}

void factoryReset() {
    LOG_WARN("Сброс до заводских настроек");
    preferences.begin("thermostat", false); preferences.clear(); preferences.end();
    preferences.begin("wifi", false); preferences.clear(); preferences.end();
    clearLogs();
    clearStats();
    delay(300);
    ESP.restart();
}

void checkBootButton() {
    if (digitalRead(BOOT_BUTTON_PIN) == LOW) {
        if (buttonPressStart == 0) buttonPressStart = millis();
        else if (millis() - buttonPressStart > RESET_HOLD_TIME) factoryReset();
    } else {
        if (buttonPressStart > 0 && millis() - buttonPressStart > 100 && buzzerEnabled) buzzerClick();
        buttonPressStart = 0;
    }
}

// ========== Wi-Fi & NTP ==========
static unsigned long lastApRetryCheck = 0;
static bool ntpInitialized = false;

void syncNTP() {
    configTime(5 * 3600, 0, "pool.ntp.org", "time.nist.gov");
    ntpInitialized = true;
}

static bool getSavedWifiCredentials(String &ssid, String &pass) {
    preferences.begin("wifi", true);
    ssid = preferences.getString("ssid", "");
    pass = preferences.getString("password", "");
    preferences.end();
    return !ssid.isEmpty();
}

static bool beginWifiStation(bool keepApAlive = false) {
    String ssid, pass;
    if (!getSavedWifiCredentials(ssid, pass)) return false;

    wifiPsConfigured = false;
    WiFi.mode(keepApAlive ? WIFI_AP_STA : WIFI_STA);
    WiFi.setHostname("thermosmart");
    WiFi.setAutoReconnect(true);
    WiFi.begin(ssid.c_str(), pass.c_str());
    return true;
}

bool connectToWiFi() {
    if (!beginWifiStation(false)) return false;

    // Даём роутеру до 15 секунд на авторизацию и выдачу IP по DHCP
    unsigned long startMs = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - startMs < 15000UL)) {
        esp_task_wdt_reset();
        delay(250);
    }

    if (WiFi.status() == WL_CONNECTED) {
        LOG_INFO("Wi-Fi подключен: %s (%s)", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
        return true;
    }
    return false;
}

void startAPMode() {
    if (!apModeActive) {
        apModeActive = true;
        wifiPsConfigured = false;
        lastApRetryCheck = millis();
        WiFi.mode(WIFI_AP_STA);
        WiFi.softAP(AP_SSID, AP_PASSWORD);
        dnsServer.start(53, "*", WiFi.softAPIP());
        LOG_WARN("Запущена точка доступа: %s (%s)", AP_SSID, WiFi.softAPIP().toString().c_str());
    }
}

void stopAPMode() {
    if (apModeActive) {
        dnsServer.stop();
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        apModeActive = false;
        LOG_INFO("Точка доступа остановлена, переход в штатный режим STA");
    }
}

static void maintainNetworkHealth() {
    if (WiFi.status() != WL_CONNECTED) {
        wifiPsConfigured = false;
        return;
    }

    if (!wifiPsConfigured) {
        esp_wifi_set_ps(WIFI_PS_NONE);
        wifiPsConfigured = true;
    }

    unsigned long now = millis();
    if (now - lastGratuitousArpMs >= 25000UL) {
        lastGratuitousArpMs = now;
        tcpip_callback_with_block(sendGratuitousArpCb, nullptr, 0);
    }
}

void checkWiFi() {
    if (pendingWifiConnect && millis() >= wifiConnectAtMs) {
        pendingWifiConnect = false;
        preferences.begin("wifi", false);
        preferences.putString("ssid", pendingWifiSsid);
        preferences.putString("password", pendingWifiPass);
        preferences.end();
        if (pendingSaveSettings) {
            pendingSaveSettings = false;
            saveAllSettings();
        }
        dataStoreSaveBackup();
        ESP.restart();
    }

    unsigned long now = millis();

    if (WiFi.status() == WL_CONNECTED) {
        if (apModeActive) {
            LOG_INFO("Домашний Wi-Fi обнаружен: %s (%s)", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
            stopAPMode();
        }
        if (!ntpInitialized) {
            syncNTP();
        }
        wifiReconnectFails = 0;
        return;
    }

    wifiPsConfigured = false;

    if (apModeActive) {
        if (now - lastApRetryCheck >= 180000UL) {
            lastApRetryCheck = now;
            if (beginWifiStation(true)) {
                LOG_INFO("Фоновая проверка доступности домашнего Wi-Fi...");
            }
        }
        return;
    }

    if (now - lastWiFiCheck >= 15000UL) {
        lastWiFiCheck = now;
        wifiReconnectFails++;

        if (wifiReconnectFails >= 5) {
            wifiReconnectFails = 0;
            LOG_WARN("Мягкий перезапуск Wi-Fi интерфейса...");
            WiFi.disconnect(false);
            beginWifiStation(false);
        } else {
            LOG_WARN("Потерян Wi-Fi, попытка переподключения (%u/5)...", wifiReconnectFails);
            WiFi.reconnect();
        }
    }
}

// ========== Логика термостата ==========
String getCurrentPeriod() {
    time_t now = time(nullptr);
    if (now < 100000) return "day";
    struct tm* ti = localtime(&now);
    char cur[6];
    snprintf(cur, sizeof(cur), "%02d:%02d", ti->tm_hour, ti->tm_min);
    if (strcmp(cur, nightStart.c_str()) >= 0 || strcmp(cur, dayStart.c_str()) < 0) return "night";
    return "day";
}

float getCurrentTarget() {
    if (currentMode == "manual") return manualRelay ? MAX_TEMP : MIN_TEMP;
    if (currentMode == "auto") return autoTarget;
    return getCurrentPeriod() == "night" ? nightTemp : dayTemp;
}

void updateThermostatLogic() {
    float target = getCurrentTarget();
    bool newState = relayState;

    if (sensorFault && currentMode != "manual") {
        newState = false;
    } else if (currentMode == "manual") {
        newState = manualRelay;
    } else {
        if (!relayState && currentTemp <= target - hysteresis) newState = true;
        else if (relayState && currentTemp >= target) newState = false;
    }

    if (newState != relayState) {
        relayState = newState;
        digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
        digitalWrite(LED_PIN, relayState ? HIGH : LOW);
        if (buzzerEnabled) {
            if (relayState) buzzerLongBeep();
            else buzzerDoubleLongBeep();
        }
        LOG_RELAY(relayState, currentTemp, currentHum, target);
    }
}

void updateSensorFaultAlarm() {
    if (!sensorFault) { nextSensorAlarmAt = 0; return; }
    unsigned long now = millis();
    if (nextSensorAlarmAt == 0 || now >= nextSensorAlarmAt) {
        if (buzzerEnabled) buzzerDoubleLongBeep();
        nextSensorAlarmAt = now + SENSOR_ALARM_INTERVAL;
    }
}

void checkMemory() {
    if (millis() - lastMemCheck > MEMORY_CHECK_INTERVAL) {
        lastMemCheck = millis();
        if (ESP.getFreeHeap() < CRITICAL_MEMORY_THRESHOLD) {
            LOG_ERROR("Критически мало RAM: %u Б, перезагрузка", ESP.getFreeHeap());
            if (pendingSaveSettings) {
                pendingSaveSettings = false;
                saveAllSettings();
            }
            dataStoreSaveBackup();
            ESP.restart();
        }
    }
}

// ========== SETUP & LOOP ==========
void setup() {
    Serial.begin(115200);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    esp_task_wdt_config_t wdt_cfg = {
        .timeout_ms = 10000,
        .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,
        .trigger_panic = true
    };
    esp_task_wdt_reconfigure(&wdt_cfg);
    esp_task_wdt_add(NULL);

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(100000);

    dataStoreInit();
    loadSettings();
    buzzerInit(BUZZER_PIN);
    if (buzzerEnabled) buzzerDoubleClick();

    // Запускаем датчик и логику реле сразу, не дожидаясь Wi-Fi
    readSensors();
    updateThermostatLogic();
    lastSensorRead = millis();

    LOG_INFO("Запуск ThermoSmart v" FW_VERSION " (Free Heap: %u B)", ESP.getFreeHeap());

    WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
        if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
            evWifiDiscReason = info.wifi_sta_disconnected.reason;
            evWifiDiscPending = true;
        } else if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
            evWifiGotIpPending = true;
        }
    });

    if (connectToWiFi()) {
        syncNTP();
    } else {
        startAPMode();
    }

    initAsyncWebServer();
}

void loop() {
    esp_task_wdt_reset();
    checkBootButton();
    checkMemory();

    if (evWifiDiscPending) {
        evWifiDiscPending = false;
        LOG_WARN("WIFI_DISC reason=%u", evWifiDiscReason);
    }
    if (evWifiGotIpPending) {
        evWifiGotIpPending = false;
        LOG_INFO("WIFI_GOT_IP %s rssi=%d", WiFi.localIP().toString().c_str(), WiFi.RSSI());
    }
    if (millis() - lastDiagLogMs >= 300000UL) {
        lastDiagLogMs = millis();
        LOG_INFO("STAT st=%d rssi=%d heap=%u min=%u",
                 (int)WiFi.status(), WiFi.RSSI(),
                 ESP.getFreeHeap(), ESP.getMinFreeHeap());
    }

    if (pendingSaveSettings) {
        pendingSaveSettings = false;
        saveAllSettings();
    }

    checkWiFi();
    maintainNetworkHealth();

    if (apModeActive) dnsServer.processNextRequest();

    if (millis() - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = millis();
        if (readSensors()) statsUpdate(currentTemp, currentHum);
        updateThermostatLogic();
    }

    buzzerUpdate();
    updateSensorFaultAlarm();
    dataStoreLoop();
    webServerLoop();
    delay(10);
}
