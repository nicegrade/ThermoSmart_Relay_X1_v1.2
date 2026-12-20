#include "data_store.h"
#include "config.h"
#include <LittleFS.h>
#include <time.h>
#include <stdarg.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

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
static uint32_t lastStatTs = 0;
static bool dirtyStats = false;
static unsigned long lastBackupMs = 0;

#define RAM_LOG_CAPACITY 100
#define RAM_LOG_LINE_LEN 160
static char ramLogs[RAM_LOG_CAPACITY][RAM_LOG_LINE_LEN];
static uint8_t logHead = 0;
static uint8_t logCount = 0;
static size_t totalLogBytes = 0;

static SemaphoreHandle_t storeMutex = nullptr;

static inline bool lockStore(TickType_t timeout = pdMS_TO_TICKS(200)) {
    return storeMutex && (xSemaphoreTake(storeMutex, timeout) == pdTRUE);
}

static inline void unlockStore() {
    if (storeMutex) xSemaphoreGive(storeMutex);
}

static void formatTimestamp(char* buf, size_t len) {
    time_t now = time(nullptr);
    struct tm ti;
    if (now >= 100000 && localtime_r(&now, &ti) && strftime(buf, len, "%Y-%m-%d %H:%M:%S", &ti) > 0) {
        return;
    }
    unsigned long sec = millis() / 1000;
    unsigned long min = sec / 60;
    unsigned long hr = min / 60;
    snprintf(buf, len, "uptime %lud %02lu:%02lu:%02lu", hr / 24, hr % 24, min % 60, sec % 60);
}

// Вызывается только при захваченном storeMutex
static void pushRamLogUnsafe(const char* entry) {
    if (logCount == RAM_LOG_CAPACITY) {
        totalLogBytes -= strlen(ramLogs[logHead]) + 1;
    } else {
        logCount++;
    }
    strncpy(ramLogs[logHead], entry, RAM_LOG_LINE_LEN - 1);
    ramLogs[logHead][RAM_LOG_LINE_LEN - 1] = '\0';
    totalLogBytes += strlen(ramLogs[logHead]) + 1;
    logHead = (logHead + 1) % RAM_LOG_CAPACITY;
}

// Вызывается только при захваченном storeMutex
static void appendLogFlashUnsafe(const char* entry) {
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
    if (!storeMutex) {
        storeMutex = xSemaphoreCreateMutex();
    }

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
                statHead = 0;
                statCount = 0;
            } else if (statCount > 0) {
                uint16_t lastIdx = (statHead == 0) ? (STATS_CAPACITY - 1) : (statHead - 1);
                lastStatTs = statRing[lastIdx].ts;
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
                if (l.length() > 3) pushRamLogUnsafe(l.c_str());
            }
            lf.close();
        }
    }
}

void dataStoreSaveBackup() {
    if (!statRing || !dirtyStats) return;
    if (!lockStore(pdMS_TO_TICKS(500))) return;

    File f = LittleFS.open(STATS_FILE, FILE_WRITE);
    if (f) {
        f.write((uint8_t*)&statHead, sizeof(statHead));
        f.write((uint8_t*)&statCount, sizeof(statCount));
        f.write((uint8_t*)statRing, sizeof(StatPoint) * STATS_CAPACITY);
        f.close();
        dirtyStats = false;
        lastBackupMs = millis();
    }
    unlockStore();
}

void dataStoreLoop() {
    if (dirtyStats && (millis() - lastBackupMs >= BACKUP_INTERVAL_MS)) {
        dataStoreSaveBackup();
    }
}

static void writeLog(const char* level, const char* msg) {
    char ts[32];
    formatTimestamp(ts, sizeof(ts));

    char entry[RAM_LOG_LINE_LEN];
    snprintf(entry, sizeof(entry), "[%s] [%s] %s", ts, level, msg);

    if (lockStore()) {
        pushRamLogUnsafe(entry);
        appendLogFlashUnsafe(entry);
        unlockStore();
    }
}

void logInfo(const char* fmt, ...) {
    char buf[120];
    va_list args; va_start(args, fmt); vsnprintf(buf, sizeof(buf), fmt, args); va_end(args);
    writeLog("INFO", buf);
}

void logWarn(const char* fmt, ...) {
    char buf[120];
    va_list args; va_start(args, fmt); vsnprintf(buf, sizeof(buf), fmt, args); va_end(args);
    writeLog("WARN", buf);
}

void logError(const char* fmt, ...) {
    char buf[120];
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
    if (!lockStore()) return out;

    out.reserve(totalLogBytes + 32);
    uint8_t start = (logCount < RAM_LOG_CAPACITY) ? 0 : logHead;
    for (uint8_t i = 0; i < logCount; i++) {
        uint8_t idx = (start + i) % RAM_LOG_CAPACITY;
        out += ramLogs[idx];
        out += '\n';
    }
    unlockStore();
    return out;
}

size_t getLogsSize() { return totalLogBytes; }
uint16_t getLogsCount() { return logCount; }

bool clearLogs() {
    if (!lockStore(pdMS_TO_TICKS(500))) return false;
    logHead = 0;
    logCount = 0;
    totalLogBytes = 0;
    memset(ramLogs, 0, sizeof(ramLogs));
    LittleFS.remove(LOG_FILE);
    LittleFS.remove(LOG_OLD_FILE);
    unlockStore();

    writeLog("INFO", "Журнал событий очищен");
    return true;
}

void statsUpdate(float temp, float hum) {
    if (!statRing || isnan(temp) || isnan(hum)) return;
    time_t now = time(nullptr);
    if (now < 100000) return;

    uint32_t nowTs = (uint32_t)now;
    uint32_t intervalSec = STATS_INTERVAL_MS / 1000UL;
    if (lastStatTs > 0 && nowTs > lastStatTs && (nowTs - lastStatTs) < intervalSec) {
        return;
    }

    StatPoint pt;
    pt.ts     = nowTs;
    pt.temp10 = (int16_t)roundf(temp * 10.0f);
    pt.hum    = (uint8_t)constrain((int)roundf(hum), 0, 100);

    if (lockStore()) {
        statRing[statHead] = pt;
        statHead = (statHead + 1) % STATS_CAPACITY;
        if (statCount < STATS_CAPACITY) statCount++;
        lastStatTs = nowTs;
        dirtyStats = true;
        unlockStore();
    }
}

String getStatsJson(int days) {
    time_t now = time(nullptr);
    uint32_t win = (uint32_t)days * 86400UL;
    uint32_t from = (now > (time_t)win) ? (uint32_t)(now - win) : 0;

    String out;
    if (!lockStore()) return "{\"data\":[]}";

    out.reserve(statCount * 34 + 32);
    out = "{\"data\":[";

    bool first = true;
    char item[64];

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
    unlockStore();

    out += "]}";
    return out;
}

bool clearStats() {
    if (!lockStore(pdMS_TO_TICKS(500))) return false;
    statHead = 0;
    statCount = 0;
    lastStatTs = 0;
    dirtyStats = false;
    LittleFS.remove(STATS_FILE);
    unlockStore();
    return true;
}
