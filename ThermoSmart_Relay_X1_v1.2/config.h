#ifndef THERMOSTAT_CONFIG_H
#define THERMOSTAT_CONFIG_H

#include <Arduino.h>

#define FW_VERSION              "2.0.0"

// ========== Пины для ESP32 Relay X1 v1.2 ==========
#define RELAY_PIN               16      // Реле (GPIO16)
#define LED_PIN                 23      // Встроенный светодиод (GPIO23)
#define BUZZER_PIN              22      // Зуммер (GPIO22)
#define BOOT_BUTTON_PIN         0       // Кнопка BOOT (GPIO0)

// ========== I2C для датчика SHTC3 ==========
#define I2C_SDA_PIN             4
#define I2C_SCL_PIN             5
#define SHTC3_ADDR              0x70

// ========== Калибровка датчика ==========
#define TEMP_CALIBRATION        -3.0f
#define HUM_CALIBRATION         0.0f

// ========== Тайминги ==========
#define SENSOR_READ_INTERVAL    2000UL
#define SENSOR_FAILURE_THRESHOLD 5
#define SENSOR_ALARM_INTERVAL   5000UL
#define RESET_HOLD_TIME         5000UL
#define MEMORY_CHECK_INTERVAL   60000UL

// ========== Хранение данных (RAM + редкий бэкап в LittleFS) ==========
#define STATS_FILE              "/stats.bin"
#define LOG_FILE                "/logs.txt"
#define LOG_OLD_FILE            "/logs.bak"
#define LOG_MAX_SIZE            16384       // 16 КБ на файл
#define STATS_CAPACITY          720         // 30 дней при записи раз в час (~5.7 КБ RAM)
#define STATS_INTERVAL_MS       3600000UL   // Запись точки статистики раз в 1 час
#define BACKUP_INTERVAL_MS      21600000UL  // Бэкап RAM -> Flash раз в 6 часов

// ========== Настройки по умолчанию ==========
#define DEFAULT_AUTO_TARGET     22.0f
#define DEFAULT_HYSTERESIS      0.5f
#define DEFAULT_DAY_TEMP        22.0f
#define DEFAULT_NIGHT_TEMP      18.0f
#define DEFAULT_DAY_START       "07:00"
#define DEFAULT_NIGHT_START     "23:00"
#define DEFAULT_MODE            "auto"
#define DEFAULT_PASSWORD        "admin"
#define AP_SSID                 "ThermoSmart"
#define AP_PASSWORD             "18101990"

// ========== Пределы и память ==========
#define MIN_TEMP                1.0f
#define MAX_TEMP                30.0f
#define MIN_HYSTERESIS          0.1f
#define MAX_HYSTERESIS          2.0f
#define CRITICAL_MEMORY_THRESHOLD 25000

#endif
