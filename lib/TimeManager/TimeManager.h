#pragma once

#include <Arduino.h>
#include <functional>

class TimeManager {
public:
  using Callback = std::function<void()>;

  static TimeManager& instance() {
    static TimeManager instance;
    return instance;
  }

  TimeManager(const TimeManager&) = delete;
  TimeManager& operator=(const TimeManager&) = delete;

  void setup();
  void loop();

  String currentTimeText() const;
  String currentDateText() const;
  String currentWeekdayText() const;
  uint32_t unixTime() const;
  uint8_t second() const;
  uint8_t minute() const;
  uint8_t hour() const;
  uint8_t day() const;
  uint8_t month() const;
  uint16_t year() const;

  void setTimezone(const String& timezone);
  void setNtpServer(const String& server);
  void setMinuteChangedCallback(Callback callback);
  void setSecondChangedCallback(Callback callback);
  void setHourChangedCallback(Callback callback);

private:
  TimeManager() = default;

  void updateTimeState();
  bool isDstActive() const;
  void notifyIfChanged();

  String timezone_{"Europe/Berlin"};
  String ntpServer_{"pool.ntp.org"};
  Callback minuteChangedCallback_;
  Callback secondChangedCallback_;
  Callback hourChangedCallback_;
  uint8_t second_{0};
  uint8_t minute_{0};
  uint8_t hour_{0};
  uint8_t day_{1};
  uint8_t month_{1};
  uint16_t year_{1970};
  bool initialized_{false};
  unsigned long lastLoopAt_{0};
};
