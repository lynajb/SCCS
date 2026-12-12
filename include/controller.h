#pragma once
enum State { NORMAL, COOLING, DOOR_OPEN, ALARM };
State getState();
void initController();
void updateController();   // call every loop
bool coolingIsOn();
bool doorAlarmIsOn();
bool tempAlarmIsOn();
bool humidityWarningIsOn();
bool lightWarningIsOn();
bool sensorAlarmIsOn();