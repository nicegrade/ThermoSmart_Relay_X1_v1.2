#ifndef THERMOSTAT_DATA_STORE_H
#define THERMOSTAT_DATA_STORE_H

#include <Arduino.h>

void dataStoreInit();
void dataStoreLoop();
void dataStoreSaveBackup();

// Логирование
void logInfo(const char* fmt, ...);
void logWarn(const char* fmt, ...);
void logError(const char* fmt, ...);
void logRelay(bool state, float temp, float hum, float target);
String getLogsText();
size_t getLogsSize();
uint16_t getLogsCount();
bool clearLogs();

// Статистика
void statsUpdate(float temp, float hum);
String getStatsJson(int days);
bool clearStats();

#define LOG_INFO(...)  logInfo(__VA_ARGS__)
#define LOG_WARN(...)  logWarn(__VA_ARGS__)
#define LOG_ERROR(...) logError(__VA_ARGS__)
#define LOG_RELAY(s, t, h, trg) logRelay(s, t, h, trg)

#endif
