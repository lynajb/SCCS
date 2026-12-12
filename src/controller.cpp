#include <Arduino.h>
#include "controller.h"
#include "sensors.h"
#include "alarm.h"
#define SEUIL_CRITIQUE 8.0   // température critique
#define DELAI_CAPTEUR 10000   // 10 s

static unsigned long invalidSince = 0;
static bool sensorAlarm = false;
static bool tempAlarm = false;
#define PIN_RELAY 26
#define SEUIL_BAS 2.0   // arrêt du refroidissement (fixe)

#define SEUIL_HUMIDITE 85.0    // % : avertissement au-dessus
#define SEUIL_LUMIERE 2500   //  50 lux : under this value, light is on

static bool humidityWarning = false;
static bool lightWarning = false;

static bool cooling = false;
#define DELAI_PORTE 30000   // 30 s
static State state = NORMAL;
static unsigned long doorOpenSince = 0;
static bool doorAlarm = false;

void initController() {
  pinMode(PIN_RELAY, OUTPUT);
}
void updateController() {
    humidityWarning = dhtSensorOk() && readHumidity() > SEUIL_HUMIDITE;
    lightWarning = readLight() < SEUIL_LUMIERE && !DoorState();   // lumière porte fermée
  float temp = readStorageTemp();
  float seuilHaut = readSetpoint();   // réglé par le potentiomètre (4 à 6 °C)

  // porte : alarme après 30 s d'ouverture
  if (DoorState()) {
    if (doorOpenSince == 0) {
      doorOpenSince = millis();        // la porte vient de s'ouvrir
    }
    if (millis() - doorOpenSince > DELAI_PORTE) {
      if (!doorAlarm) logAlert("PORTE", readStorageTemp());   // une seule fois au début de l'alarme
      doorAlarm = true;
    }
  } else {
    doorOpenSince = 0;                 // porte fermée : remise à zéro
    doorAlarm = false;
  }
  // capteur invalide depuis plus de 10 s : alarme
  if (storageSensorOk()) {
    invalidSince = 0;
    sensorAlarm = false;
  } else {
    if (invalidSince == 0) invalidSince = millis();
    if (millis() - invalidSince > DELAI_CAPTEUR) {
      if (!sensorAlarm) logAlert("CAPTEUR", 0);
      sensorAlarm = true;
    }
  }
  // refroidissement
  if (storageSensorOk()) {
      bool tropChaud = temp > SEUIL_CRITIQUE;
    if (tropChaud && !tempAlarm) logAlert("TEMP", temp);     // une seule fois au début de l'alarme
    tempAlarm = tropChaud;
    if (temp > seuilHaut) {
      cooling = true;
    } else if (temp <= SEUIL_BAS) {
      cooling = false;
    }
  } else {
    tempAlarm = false;   // mesure non fiable : pas d'alarme sur une valeur invalide
    cooling = false;   // pas de mesure valide, compresseur arrêté
  }
  digitalWrite(PIN_RELAY, cooling);
    // etat systeme par ordre de priorite
  if (tempAlarm || doorAlarm || sensorAlarm) state = ALARM;
  else if (DoorState())       state = DOOR_OPEN;   // ouverte (pas encore 30s)
  else if (cooling)           state = COOLING;
  else                        state = NORMAL;
}

State getState() {
  return state;
}

bool coolingIsOn() {
  return cooling;
}
bool doorAlarmIsOn() {
  return doorAlarm;
}
bool tempAlarmIsOn() {
  return tempAlarm;
}
bool humidityWarningIsOn() {
  return humidityWarning;
}
bool lightWarningIsOn() {
  return lightWarning;
}
bool sensorAlarmIsOn() {
  return sensorAlarm;
}