#pragma once

#include "IDisplay.h"

class LCD2004Display : public IDisplay {
public:
  LCD2004Display();

  void setup() override;
  void loop() override;
  void refresh() override;
  void clear() override;
  void backlightOn() override;
  void backlightOff() override;
  void setBrightness(uint8_t brightness) override;
  void showClock(const String& timeText) override;
  void showClock(const String& timeText, const String& dateText, const String& weekdayText,
                 const String& wifiState, const String& speakerState, const String& otaState);
  void showAlarm(const String& alarmText) override;
  void showStatus(const String& statusText) override;
  void showAlarmStatus(bool enabled) override;
  void showWifiStatus(bool connected) override;
  void showMessage(const String& message) override;
  void showMenu(const String& title, const String& option1, const String& option2) override;

private:
  void writeLine(uint8_t row, const String& text);
  void markAllDirty();
  void markRowDirty(uint8_t row);
  void setCell(uint8_t row, uint8_t col, char value);

  static constexpr uint8_t kRows = 4;
  static constexpr uint8_t kCols = 20;
  static constexpr uint8_t kMaxChars = kCols + 1;

  uint8_t brightness_ = 70;
  bool backlightOn_ = true;
  bool initialized_ = false;
  char buffer_[kRows][kMaxChars]{};
  bool dirty_[kRows][kCols]{};
};
