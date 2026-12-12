#include <Arduino.h>
#include "alarm.h"

#define PIN_LED_GREEN  27
#define PIN_LED_YELLOW 33
#define PIN_LED_RED    32
#define PIN_BUZZER     25
#define LOG_SIZE 5

static const char* logCause[LOG_SIZE];
static unsigned long logTime[LOG_SIZE];   // secondes depuis le démarrage
static float logTemp[LOG_SIZE];
static int logCount = 0;                  // nombre total d'alertes enregistrées

void initAlarm() {
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
}

void setLeds(int g, int y, int r) {
  digitalWrite(PIN_LED_GREEN, g);
  digitalWrite(PIN_LED_YELLOW, y);
  digitalWrite(PIN_LED_RED, r);
}

// bips : 500 ms de son, 500 ms de silence
void buzzerUpdate(bool alarmOn) {
  static bool sounding = false;
  bool shouldSound = alarmOn && (millis() / 500) % 2 == 0;

  if (shouldSound == sounding) return; 
  sounding = shouldSound;

  if (sounding) tone(PIN_BUZZER, 2300);
  else noTone(PIN_BUZZER);
}
// enregistre une alerte ; quand c'est plein, la plus ancienne est écrasée
void logAlert(const char* cause, float temp) {
  int k = logCount % LOG_SIZE;
  logCause[k] = cause;
  logTime[k] = millis() / 1000;
  logTemp[k] = temp;
  logCount++;
}

void printLog() {
  Serial.println("--- Journal des alertes (la plus récente d'abord) ---");
  for (int i = 0; i < min(logCount, LOG_SIZE); i++) {
    int k = (logCount - 1 - i) % LOG_SIZE;
    Serial.print(logTime[k]);
    Serial.print(" s  ");
    Serial.print(logCause[k]);
    Serial.print("  ");
    Serial.print(logTemp[k]);
    Serial.println(" C");
  }
}