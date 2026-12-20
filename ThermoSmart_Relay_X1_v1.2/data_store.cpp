#include "data_store.h"
#include "config.h"
#include <LittleFS.h>
#include <time.h>
#include <stdarg.h>

#pragma pack(push, 1)
struct StatPoint {
    uint32_t ts;
    int16_t  temp10;
    uint8_t  hum;
};
#pragma pack(pop)

static StatPoint* statRing = nullptr;
static uint16_t statHead = 0;
static uint16_t statCount = 0;
static bool dirtyStats = false;
static unsigned long lastStatSaveMs = 0;
static unsigned long lastBackupMs = 0;
static bool hasSavedThisBoot = false;

#define RAM_LOG_CAPACITY 100
static String ramLogs[RAM_LOG_CAPACITY];
static uint8_t logHead = 0;
static uint8_t logCount = 0;
static size_t totalLogBytes = 0;

static portMUX_TYPE storeMux = portMUX_INITIALIZER_UNLOCKED;

static String getTimestamp() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    char buf[32];
    if (now >= 100000 && t && strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t) > 0) {
        return String(buf);
    }
    unsigned long sec = millis() / 1000;
    unsigned long min = sec / 60;
    unsigned long hr = min / 60;
    snprintf(buf, sizeof(buf), "uptime %lud %02lu:%02lu:%02lu", hr / 24, hr % 24, min % 60, sec % 60);
    return String(buf);
}

static void pushRamLog(const String& entry) {
    portENTER_CRITICAL(&storeMux);
    if (logCount == RAM_LOG_CAPACITY) {
        totalLogBytes -= ramLogs[logHead].length() + 1;
    } else {
        logCount++;
    }
    ramLogs[logHead] = entry;
    totalLogBytes += entry.length() + 1;
    logHead = (logHead + 1) % RAM_LOG_CAPACITY;
    portEXIT_CRITICAL(&storeMux);
}

static void appendLogFlash(const String& entry) {
    File f = LittleFS.open(LOG_FILE, FILE_APPEND);
    if (!f) return;
    f.println(entry);
    size_t sz = f.size();
    f.close();
    if (sz > LOG_MAX_SIZE) {
        LittleFS.remove(LOG_OLD_FILE);
        LittleFS.rename(LOG_FILE, LOG_OLD_FILE);
    }
}

void dataStoreInit() {
    if (!LittleFS.begin(true)) {
        Serial.println("[FS] LittleFS mount failed!");
        return;
    }

    statRing = (StatPoint*)malloc(sizeof(StatPoint) * STATS_CAPACITY);
    if (statRing && LittleFS.exists(STATS_FILE)) {
        File f = LittleFS.open(STATS_FILE, FILE_READ);
        if (f && f.size() == sizeof(StatPoint) * STATS_CAPACITY + 4) {
            f.read((uint8_t*)&statHead, sizeof(statHead));
            f.read((uint8_t*)&statCount, sizeof(statCount));
            f.read((uint8_t*)statRing, sizeof(StatPoint) * STATS_CAPACITY);
            if (statHead >= STATS_CAPACITY || statCount > STATS_CAPACITY) {
                statHead = 0; statCount = 0;
            }
        }
        if (f) f.close();
    }

    if (LittleFS.exists(LOG_FILE)) {
        File lf = LittleFS.open(LOG_FILE, FILE_READ);
        if (lf) {
            while (lf.available()) {
                String l = lf.readStringUntil('\n');
                l.trim();
                if (l.length() > 3) pushRamLog(l);
            }
            lf.close();
        }
    }
}

void dataStoreSaveBackup() {
    if (!statRing || !dirtyStats) return;
    File f = LittleFS.open(STATS_FILE, FILE_WRITE);
    if (f) {
        f.write((uint8_t*)&statHead, sizeof(statHead));
        f.write((uint8_t*)&statCount, sizeof(statCount));
        f.write((uint8_t*)statRing, sizeof(StatPoint) * STATS_CAPACITY);
        f.close();
        dirtyStats = false;
        lastBackupMs = millis();
    }
}

void dataStoreLoop() {
    if (dirtyStats && (millis() - lastBackupMs >= BACKUP_INTERVAL_MS)) {
        dataStoreSaveBackup();
    }
}

static void writeLog(const char* level, const char* msg) {
    String entry = "[" + getTimestamp() + "] [" + level + "] " + msg;
    pushRamLog(entry);
    appendLogFlash(entry);
}

void logInfo(const char* fmt, ...) {
    char buf[200];
    va_list args; va_start(args, fmt); vsnprintf(buf, sizeof(buf), fmt, args); va_end(args);
    writeLog("INFO", buf);
}

void logWarn(const char* fmt, ...) {
    char buf[200];
    va_list args; va_start(args, fmt); vsnprintf(buf, sizeof(buf), fmt, args); va_end(args);
    writeLog("WARN", buf);
}

void logError(const char* fmt, ...) {
    char buf[200];
    va_list args; va_start(args, fmt); vsnprintf(buf, sizeof(buf), fmt, args); va_end(args);
    writeLog("ERROR", buf);
}

void logRelay(bool state, float temp, float hum, float target) {
    char buf[96];
    snprintf(buf, sizeof(buf), "%s | T: %.1f°C | H: %.0f%% | Target: %.1f°C",
             state ? "ON" : "OFF", temp, hum, target);
    writeLog("RELAY", buf);
}

String getLogsText() {
    String out;
    out.reserve(totalLogBytes + 32);
    portENTER_CRITICAL(&storeMux);
    uint8_t start = (logCount < RAM_LOG_CAPACITY) ? 0 : logHead;
    for (uint8_t i = 0; i < logCount; i++) {
        uint8_t idx = (start + i) % RAM_LOG_CAPACITY;
        out += ramLogs[idx] + "\n";
    }
    portEXIT_CRITICAL(&storeMux);
    return out;
}

size_t getLogsSize() { return totalLogBytes; }
uint16_t getLogsCount() { return logCount; }

bool clearLogs() {
    portENTER_CRITICAL(&storeMux);
    logHead = 0; logCount = 0; totalLogBytes = 0;
    for (int i = 0; i < RAM_LOG_CAPACITY; i++) ramLogs[i] = "";
    portEXIT_CRITICAL(&storeMux);

    LittleFS.remove(LOG_FILE);
    LittleFS.remove(LOG_OLD_FILE);
    writeLog("INFO", "Журнал событий очищен");
    return true;
}

void statsUpdate(float temp, float hum) {
    if (!statRing || isnan(temp) || isnan(hum)) return;
    time_t now = time(nullptr);
    if (now < 100000) return;

    unsigned long ms = millis();
    if (hasSavedThisBoot && (ms - lastStatSaveMs < STATS_INTERVAL_MS)) return;

    StatPoint pt;
    pt.ts     = (uint32_t)now;
    pt.temp10 = (int16_t)roundf(temp * 10.0f);
    pt.hum    = (uint8_t)constrain((int)roundf(hum), 0, 100);

    portENTER_CRITICAL(&storeMux);
    statRing[statHead] = pt;
    statHead = (statHead + 1) % STATS_CAPACITY;
    if (statCount < STATS_CAPACITY) statCount++;
    dirtyStats = true;
    portEXIT_CRITICAL(&storeMux);

    lastStatSaveMs = ms;
    hasSavedThisBoot = true;
}

String getStatsJson(int days) {
    time_t now = time(nullptr);
    uint32_t win = (uint32_t)days * 86400UL;
    uint32_t from = (now > (time_t)win) ? (uint32_t)(now - win) : 0;

    String out;
    out.reserve(statCount * 34 + 32);
    out = "{\"data\":[";

    bool first = true;
    char item[64];

    portENTER_CRITICAL(&storeMux);
    uint16_t start = (statCount < STATS_CAPACITY) ? 0 : statHead;
    for (uint16_t i = 0; i < statCount; i++) {
        uint16_t idx = (start + i) % STATS_CAPACITY;
        const StatPoint& pt = statRing[idx];
        if (pt.ts < from) continue;

        snprintf(item, sizeof(item), "%s{\"t\":%lu,\"tmp\":%.1f,\"hum\":%u}",
                 first ? "" : ",", (unsigned long)pt.ts, pt.temp10 / 10.0f, pt.hum);
        out += item;
        first = false;
    }
    portEXIT_CRITICAL(&storeMux);

    out += "]}";
    return out;
}

bool clearStats() {
    portENTER_CRITICAL(&storeMux);
    statHead = 0; statCount = 0; dirtyStats = false;
    portEXIT_CRITICAL(&storeMux);
    hasSavedThisBoot = false;
    LittleFS.remove(STATS_FILE);
    return true;
}
