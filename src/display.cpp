#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "display.h"

#define PIN_SDA 21
#define PIN_SCL 22

LiquidCrystal_I2C lcd(0x27, 16, 2);  // address 0x27, 16 columns, 2 rows

void initDisplay() {
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
}

// writes a line and fills the rest with spaces (erases old text)
void printLine(int row, String text) {
  while (text.length() < 16) {
    text += " ";
  }
  lcd.setCursor(0, row);
  lcd.print(text);
}

void showStatus(float temp, bool tempOk, String state) {
  String line1;
  if (tempOk) {
      line1 = "Temp: " + String(temp, 1) + (char)223 + "C"; //° symbol
  } else {
      line1 = "T: --- INVALID";  // no valid temperature
  }
  printLine(0, line1);
  printLine(1, state);
}