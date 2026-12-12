#include <Arduino.h>
#include "sensors.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

#define PIN_DHT 15
#define PIN_DOOR 14
#define PIN_MUTE 13
#define PIN_POT  35
#define PIN_LDR  34
#define PIN_DS18B20 4

//creating objects from onewire & ds & dht libraries 
OneWire oneWire(PIN_DS18B20);
DallasTemperature ds18b20(&oneWire);
DHT dht(PIN_DHT, DHT22);

float humidity = 0;
float ambientTemp = 0;
bool dhtOk = false;
unsigned long lastDhtRead = 0;

float storageTemp = 0;
bool storageOk = false;
unsigned long lastStoreRead = 0;

void initSensors() {
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_MUTE, INPUT_PULLUP);
  ds18b20.begin();
  dht.begin();
  ds18b20.setWaitForConversion(false);  //dont wait 750 ms for the measurement(freezes the program)
  ds18b20.requestTemperatures();        //1st measurement
}

//low=door closed
bool DoorState() {
  return digitalRead(PIN_DOOR) == HIGH;
}

//pressed=low
bool BtnMute() {
  return digitalRead(PIN_MUTE) == LOW;
}

float readSetpoint() {
  int raw = analogRead(PIN_POT);
  return 4.0 + (raw / 4095.0) * 2.0;   // scaled to 4.0 à 6.0 °C min & max
}

int readLight() {
  return analogRead(PIN_LDR);
}
//read the sensor once per second, without waiting
void updateSensors() {
  if (millis() - lastStoreRead >= 1000) {
    lastStoreRead = millis();

    float t = ds18b20.getTempCByIndex(0);  //reads last finished measurement of the first sensor on the wire
    ds18b20.requestTemperatures();         // start the next one

    // -127 = sensor not found, outside -20..60 = unrealistic
    if (t == DEVICE_DISCONNECTED_C || t < -20 || t > 60) {
      storageOk = false;
    } else {
      storageTemp = t;
      storageOk = true;
    }
  }
    // DHT22 : une mesure toutes les 2 s (minimum imposé par le capteur)
  if (millis() - lastDhtRead >= 2000) {
    lastDhtRead = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (isnan(h) || isnan(t)) {
      dhtOk = false;            // lecture échouée, on garde les anciennes valeurs
    } else {
      humidity = h;
      ambientTemp = t;
      dhtOk = true;
    }
  }
}
float readStorageTemp() {
  return storageTemp;
}
bool storageSensorOk() {
  return storageOk;
}
float readHumidity() {
  return humidity;
}
float readAmbientTemp() {
  return ambientTemp;
}
bool dhtSensorOk() {
  return dhtOk;
}