#include <Arduino.h>
#include "sensors.h"
#include "display.h"
#include "alarm.h"
#include "controller.h"

unsigned long lastPrint = 0;
unsigned long lastDisplay = 0;
bool muted = false;

void setup() {
  Serial.begin(115200);
  initSensors();
  initDisplay();
  initAlarm();
  initController();
}

void loop() {
  updateSensors();
  updateController();
  if (Serial.available() && Serial.read() == 'l') printLog();   // taper 'l' pour afficher le journal
  State etat = getState();
  bool alarme = (etat == ALARM);

  bool clignote = (millis() / 500) % 2;
  setLeds(etat == NORMAL, coolingIsOn(), alarme && clignote);

  if (BtnMute()) muted = true;
  if (!alarme) muted = false;
  buzzerUpdate(alarme && !muted);
  // refresh the screen 3 times per second
  if (millis() - lastDisplay >= 300) {
    lastDisplay = millis();
    String texte = "NORMAL";
    if (etat == COOLING)   texte = "COOLING";
    if (etat == DOOR_OPEN) texte = "DOOR OPEN";
        if (etat == ALARM) {
      if (tempAlarmIsOn()) texte = "ALARM: TEMP";
      else if (sensorAlarmIsOn()) texte = "ALARM: SENSOR";
      else texte = "ALARM: DOOR";
    }
    if (etat == NORMAL || etat == COOLING) {
    if (humidityWarningIsOn()) texte += " HUM";
    if (lightWarningIsOn()) texte += " LUX";
    }
    showStatus(readStorageTemp(), storageSensorOk(), texte);
  }
  // print once per second
  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();
    Serial.print("Store: ");
    Serial.print(readStorageTemp());
    Serial.print("  ok: ");
    Serial.print(storageSensorOk());
    Serial.print("  Door open: ");
    Serial.print(DoorState());
    Serial.print("  Mute: ");
    Serial.print(BtnMute());
    Serial.print("  Setpoint: ");
    Serial.print(readSetpoint());
    Serial.print("  Hum: ");
    Serial.print(readHumidity());
    Serial.print("  Light: ");
    Serial.println(readLight());
  }}