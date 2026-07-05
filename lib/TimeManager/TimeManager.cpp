#include "TimeManager.h"

#include <WiFi.h>
#include <time.h>

#include "Config.h"
#include "Display.h"

namespace {
constexpr const char* kDefaultTimezone = "Europe/Berlin";
constexpr const char* kDefaultNtpServer = "pool.ntp.org";

String weekdayName(const tm& timeInfo) {
  switch (timeInfo.tm_wday) {
    case 0: return "Sun";
    case 1: return "Mon";
    case 2: return "Tue";
    case 3: return "Wed";
    case 4: return "Thu";
    case 5: return "Fri";
    default: return "Sat";
  }
}
}  // namespace

void TimeManager::setup() {
  timezone_ = Config::instance().timezone();
  if (timezone_.isEmpty()) {
    timezone_ = kDefaultTimezone;
  }

  ntpServer_ = Config::instance().ntpServer();
  if (ntpServer_.isEmpty()) {
    ntpServer_ = kDefaultNtpServer;
  }

  configTime(0, 0, ntpServer_.c_str());
  setenv("TZ", timezone_.c_str(), 1);
  tzset();

  Serial.println("Time manager initialized");
}

void TimeManager::loop() {
  if (millis() - lastLoopAt_ >= 1000) {
    lastLoopAt_ = millis();
    updateTimeState();
    Display::instance().currentDisplay().showClock(currentTimeText());
  }
}

String TimeManager::currentTimeText() const {
  char buffer[9];
  snprintf(buffer, sizeof(buffer), "%02u:%02u:%02u", hour_, minute_, second_);
  return String(buffer);
}

String TimeManager::currentDateText() const {
  char buffer[11];
  snprintf(buffer, sizeof(buffer), "%04u-%02u-%02u", year_, month_, day_);
  return String(buffer);
}

String TimeManager::currentWeekdayText() const {
  time_t now = unixTime();
  struct tm timeInfo;
  gmtime_r(&now, &timeInfo);
  return weekdayName(timeInfo);
}

uint32_t TimeManager::unixTime() const {
  struct tm timeInfo {};
  timeInfo.tm_year = year_ - 1900;
  timeInfo.tm_mon = month_ - 1;
  timeInfo.tm_mday = day_;
  timeInfo.tm_hour = hour_;
  timeInfo.tm_min = minute_;
  timeInfo.tm_sec = second_;
  return static_cast<uint32_t>(mktime(&timeInfo));
}

uint8_t TimeManager::second() const {
  return second_;
}

uint8_t TimeManager::minute() const {
  return minute_;
}

uint8_t TimeManager::hour() const {
  return hour_;
}

uint8_t TimeManager::day() const {
  return day_;
}

uint8_t TimeManager::month() const {
  return month_;
}

uint16_t TimeManager::year() const {
  return year_;
}

void TimeManager::setTimezone(const String& timezone) {
  timezone_ = timezone;
  setenv("TZ", timezone_.c_str(), 1);
  tzset();
}

void TimeManager::setNtpServer(const String& server) {
  ntpServer_ = server;
}

void TimeManager::setMinuteChangedCallback(Callback callback) {
  minuteChangedCallback_ = std::move(callback);
}

void TimeManager::setSecondChangedCallback(Callback callback) {
  secondChangedCallback_ = std::move(callback);
}

void TimeManager::setHourChangedCallback(Callback callback) {
  hourChangedCallback_ = std::move(callback);
}

void TimeManager::updateTimeState() {
  time_t now = time(nullptr);
  struct tm timeInfo;
  localtime_r(&now, &timeInfo);

  const uint8_t previousSecond = second_;
  const uint8_t previousMinute = minute_;
  const uint8_t previousHour = hour_;

  second_ = static_cast<uint8_t>(timeInfo.tm_sec);
  minute_ = static_cast<uint8_t>(timeInfo.tm_min);
  hour_ = static_cast<uint8_t>(timeInfo.tm_hour);
  day_ = static_cast<uint8_t>(timeInfo.tm_mday);
  month_ = static_cast<uint8_t>(timeInfo.tm_mon + 1);
  year_ = static_cast<uint16_t>(timeInfo.tm_year + 1900);

  if (!initialized_) {
    initialized_ = true;
    return;
  }

  if (previousSecond != second_) {
    if (secondChangedCallback_) {
      secondChangedCallback_();
    }
  }
  if (previousMinute != minute_) {
    if (minuteChangedCallback_) {
      minuteChangedCallback_();
    }
  }
  if (previousHour != hour_) {
    if (hourChangedCallback_) {
      hourChangedCallback_();
    }
  }
}

bool TimeManager::isDstActive() const {
  return false;
}

void TimeManager::notifyIfChanged() {
}
