#pragma once
//initialisation
void initSensors();
//door
bool DoorState();      //true=open
//btn mute
bool BtnMute();  //true=pressed
float readSetpoint();  // setpoint in °C chosen by potentio
//ldr
int readLight(); //raw value ldr(0-4095)
//storage temp
void updateSensors(); //new measure every second
float readStorageTemp();   //last good value
bool storageSensorOk();    // false if sensor missing or value impossible
//dht22
float readHumidity();      //last good value, %
float readAmbientTemp();   //last good value, °C
bool dhtSensorOk();        //false if the last reading failed