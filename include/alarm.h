#pragma once

void initAlarm();
void setLeds(int g, int y, int r);// 1 = on, 0 = off
void buzzerUpdate(bool alarmOn);  
void logAlert(const char* cause, float temp);
void printLog();