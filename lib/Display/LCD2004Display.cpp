#include "LCD2004Display.h"

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

namespace {
LiquidCrystal_I2C* lcdInstance = nullptr;
}

LCD2004Display::LCD2004Display() = default;

void LCD2004Display::setup() {
  if (lcdInstance == nullptr) {
    lcdInstance = new LiquidCrystal_I2C(0x27, 20, 4);
    lcdInstance->init();
    lcdInstance->clear();
  }
  initialized_ = false;
  markAllDirty();
  clear();
  showMessage("Radiowecker v1");
  refresh();
}

void LCD2004Display::loop() {
  refresh();
}

void LCD2004Display::refresh() {
  if (lcdInstance == nullptr) {
    return;
  }

  if (!initialized_) {
    lcdInstance->clear();
    initialized_ = true;
  }

  for (uint8_t row = 0; row < kRows; ++row) {
    for (uint8_t col = 0; col < kCols; ++col) {
      if (!dirty_[row][col]) {
        continue;
      }
      lcdInstance->setCursor(col, row);
      lcdInstance->write(buffer_[row][col]);
      dirty_[row][col] = false;
    }
  }
}

void LCD2004Display::clear() {
  for (uint8_t row = 0; row < kRows; ++row) {
    for (uint8_t col = 0; col < kCols; ++col) {
      buffer_[row][col] = ' ';
      dirty_[row][col] = true;
    }
    buffer_[row][kCols] = '\0';
  }
}

void LCD2004Display::backlightOn() {
  backlightOn_ = true;
  if (lcdInstance != nullptr) {
    lcdInstance->backlight();
  }
}

void LCD2004Display::backlightOff() {
  backlightOn_ = false;
  if (lcdInstance != nullptr) {
    lcdInstance->noBacklight();
  }
}

void LCD2004Display::setBrightness(uint8_t brightness) {
  brightness_ = brightness;
  if (brightness > 0) {
    backlightOn();
  } else {
    backlightOff();
  }
}

void LCD2004Display::showClock(const String& timeText) {
  writeLine(0, timeText);
}

void LCD2004Display::showClock(const String& timeText, const String& dateText, const String& weekdayText,
                               const String& wifiState, const String& speakerState, const String& otaState) {
  const String line1 = timeText.substring(0, 12) + String(" ") + wifiState.substring(0, 4);
  const String line2 = dateText.substring(0, 20);
  const String line3 = String("Alarm: ") + weekdayText.substring(0, 16);
  const String line4 = String("W:") + speakerState.substring(0, 2) + String(" O:") + otaState.substring(0, 2);

  writeLine(0, line1);
  writeLine(1, line2);
  writeLine(2, line3);
  writeLine(3, line4);
}

void LCD2004Display::showAlarm(const String& alarmText) {
  writeLine(2, alarmText);
}

void LCD2004Display::showStatus(const String& statusText) {
  writeLine(3, statusText);
}

void LCD2004Display::showAlarmStatus(bool enabled) {
  showStatus(enabled ? "Alarm aktiv" : "Kein Alarm");
}

void LCD2004Display::showWifiStatus(bool connected) {
  const String status = connected ? "WLAN ok" : "WLAN aus";
  writeLine(0, status);
}

void LCD2004Display::showMessage(const String& message) {
  clear();
  writeLine(0, message);
}

void LCD2004Display::showMenu(const String& title, const String& option1, const String& option2) {
  clear();
  writeLine(0, title);
  writeLine(1, option1);
  writeLine(2, option2);
}

void LCD2004Display::writeLine(uint8_t row, const String& text) {
  if (row >= kRows) {
    return;
  }
  const String safeText = text.substring(0, kCols);
  for (uint8_t col = 0; col < kCols; ++col) {
    const char value = (col < safeText.length()) ? safeText[col] : ' ';
    if (buffer_[row][col] != value) {
      buffer_[row][col] = value;
      dirty_[row][col] = true;
    }
  }
  buffer_[row][kCols] = '\0';
}

void LCD2004Display::markAllDirty() {
  for (uint8_t row = 0; row < kRows; ++row) {
    for (uint8_t col = 0; col < kCols; ++col) {
      dirty_[row][col] = true;
    }
  }
}

void LCD2004Display::markRowDirty(uint8_t row) {
  if (row >= kRows) {
    return;
  }
  for (uint8_t col = 0; col < kCols; ++col) {
    dirty_[row][col] = true;
  }
}

void LCD2004Display::setCell(uint8_t row, uint8_t col, char value) {
  if (row >= kRows || col >= kCols) {
    return;
  }
  if (buffer_[row][col] != value) {
    buffer_[row][col] = value;
    dirty_[row][col] = true;
  }
}
