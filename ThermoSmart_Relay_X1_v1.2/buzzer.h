#ifndef THERMOSTAT_BUZZER_H
#define THERMOSTAT_BUZZER_H

#include <Arduino.h>

static int buzzerPin = -1;
static unsigned long buzzerOffTime = 0;
static int buzzerStage = 0;
static int buzzerBeepDuration = 50;
static int buzzerPauseDuration = 50;

inline void buzzerInit(int pin) {
    buzzerPin = pin;
    pinMode(buzzerPin, OUTPUT);
    digitalWrite(buzzerPin, LOW);
    buzzerStage = 0;
}

inline void buzzerBeep(int duration) {
    if (buzzerPin < 0) return;
    buzzerStage = 0;
    digitalWrite(buzzerPin, HIGH);
    buzzerOffTime = millis() + duration;
}

inline void buzzerDouble(int beepMs, int pauseMs) {
    if (buzzerPin < 0) return;
    buzzerStage = 1;
    buzzerBeepDuration = beepMs;
    buzzerPauseDuration = pauseMs;
    digitalWrite(buzzerPin, HIGH);
    buzzerOffTime = millis() + beepMs;
}

inline void buzzerClick()          { buzzerBeep(50); }
inline void buzzerDoubleClick()    { buzzerDouble(50, 50); }
inline void buzzerLongBeep()       { buzzerBeep(800); }
inline void buzzerDoubleLongBeep() { buzzerDouble(400, 300); }

inline void buzzerUpdate() {
    if (buzzerOffTime == 0 || buzzerPin < 0) return;
    if (millis() >= buzzerOffTime) {
        digitalWrite(buzzerPin, LOW);
        buzzerOffTime = 0;
        if (buzzerStage == 1) {
            buzzerStage = 2;
            buzzerOffTime = millis() + buzzerPauseDuration;
        } else if (buzzerStage == 2) {
            buzzerStage = 3;
            digitalWrite(buzzerPin, HIGH);
            buzzerOffTime = millis() + buzzerBeepDuration;
        } else if (buzzerStage == 3) {
            buzzerStage = 0;
        }
    }
}

#endif
