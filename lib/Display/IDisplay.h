#pragma once

#include <Arduino.h>

class IDisplay {
public:
  virtual ~IDisplay() = default;

  virtual void setup() = 0;
  virtual void loop() = 0;
  virtual void refresh() = 0;
  virtual void clear() = 0;
  virtual void backlightOn() = 0;
  virtual void backlightOff() = 0;
  virtual void setBrightness(uint8_t brightness) = 0;
  virtual void showClock(const String& timeText) = 0;
  virtual void showClock(const String& timeText, const String& dateText, const String& weekdayText,
                         const String& wifiState, const String& speakerState, const String& otaState) = 0;
  virtual void showAlarm(const String& alarmText) = 0;
  virtual void showStatus(const String& statusText) = 0;
  virtual void showAlarmStatus(bool enabled) = 0;
  virtual void showWifiStatus(bool connected) = 0;
  virtual void showMessage(const String& message) = 0;
  virtual void showMenu(const String& title, const String& option1, const String& option2) = 0;
};
