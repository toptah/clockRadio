#include "AlarmManager.h"

#include <time.h>

#include "Config.h"
#include "Display.h"
#include "TimeManager.h"

namespace {
uint8_t parseHour(const String& timeText) {
  return static_cast<uint8_t>(timeText.substring(0, 2).toInt());
}

uint8_t parseMinute(const String& timeText) {
  return static_cast<uint8_t>(timeText.substring(3, 5).toInt());
}
}

void AlarmManager::setup() {
  loadAlarms();
  enabled_ = !alarms_.empty() && Config::instance().alarmEnabled();
  Display::instance().currentDisplay().showAlarmStatus(enabled_);
}

void AlarmManager::loop() {
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 5000) {
    lastUpdate = millis();
    Display::instance().currentDisplay().showAlarmStatus(enabled_);
  }
}

bool AlarmManager::addAlarm(const Alarm& alarm) {
  alarms_.push_back(alarm);
  persistAlarms();
  return true;
}

bool AlarmManager::removeAlarm(size_t index) {
  if (index >= alarms_.size()) {
    return false;
  }
  alarms_.erase(alarms_.begin() + index);
  persistAlarms();
  return true;
}

bool AlarmManager::enableAlarm(size_t index) {
  if (index >= alarms_.size()) {
    return false;
  }
  alarms_[index].active = true;
  persistAlarms();
  return true;
}

bool AlarmManager::disableAlarm(size_t index) {
  if (index >= alarms_.size()) {
    return false;
  }
  alarms_[index].active = false;
  persistAlarms();
  return true;
}

const AlarmManager::Alarm* AlarmManager::nextAlarm() const {
  for (const auto& alarm : alarms_) {
    if (!alarm.active) {
      continue;
    }
    if (isAlarmDue(alarm, TimeManager::instance().hour(), TimeManager::instance().minute(), TimeManager::instance().day())) {
      return &alarm;
    }
  }
  return nullptr;
}

const AlarmManager::Alarm* AlarmManager::alarmToday() const {
  for (const auto& alarm : alarms_) {
    if (alarm.active && matchesDay(alarm, dayOfWeekFromDate(TimeManager::instance().day(), TimeManager::instance().month(), TimeManager::instance().year()))) {
      return &alarm;
    }
  }
  return nullptr;
}

const AlarmManager::Alarm* AlarmManager::alarmTomorrow() const {
  return nullptr;
}

const AlarmManager::Alarm* AlarmManager::alarmIn12Hours() const {
  return nullptr;
}

const AlarmManager::Alarm* AlarmManager::alarmIn24Hours() const {
  return nullptr;
}

bool AlarmManager::isAlarmNow() const {
  return nextAlarm() != nullptr;
}

bool AlarmManager::isEnabled() const {
  return enabled_;
}

const std::vector<AlarmManager::Alarm>& AlarmManager::alarms() const {
  return alarms_;
}

AlarmManager::Alarm AlarmManager::fromConfigAlarm(const Config::AlarmConfig& configAlarm) {
  Alarm alarm;
  alarm.active = configAlarm.enabled;
  alarm.time = configAlarm.time;
  alarm.days = configAlarm.days;
  return alarm;
}

Config::AlarmConfig AlarmManager::toConfigAlarm(const Alarm& alarm) {
  Config::AlarmConfig configAlarm;
  configAlarm.enabled = alarm.active;
  configAlarm.time = alarm.time;
  configAlarm.days = alarm.days;
  return configAlarm;
}

void AlarmManager::persistAlarms() {
  std::vector<Config::AlarmConfig> configAlarms;
  for (const auto& alarm : alarms_) {
    configAlarms.push_back(toConfigAlarm(alarm));
  }

  Config::instance().setAlarms(configAlarms);
  Config::instance().save();
}

void AlarmManager::loadAlarms() {
  alarms_.clear();
  const auto& saved = Config::instance().alarms();
  for (const auto& configAlarm : saved) {
    alarms_.push_back(fromConfigAlarm(configAlarm));
  }
}

bool AlarmManager::matchesDay(const Alarm& alarm, uint8_t dayOfWeek) const {
  if (alarm.days.empty()) {
    return true;
  }
  for (const auto day : alarm.days) {
    if (day == dayOfWeek) {
      return true;
    }
  }
  return false;
}

bool AlarmManager::isAlarmDue(const Alarm& alarm, uint8_t hour, uint8_t minute, uint8_t dayOfWeek) const {
  if (!alarm.active) {
    return false;
  }
  if (!matchesDay(alarm, dayOfWeek)) {
    return false;
  }
  const uint8_t alarmHour = parseHour(alarm.time);
  const uint8_t alarmMinute = parseMinute(alarm.time);
  return alarmHour == hour && alarmMinute == minute;
}

uint8_t AlarmManager::dayOfWeekFromDate(uint8_t day, uint8_t month, uint16_t year) const {
  const uint16_t y = (month < 3) ? (year - 1) : year;
  const uint16_t era = (y >= 0) ? (y / 400) : (y - 399) / 400;
  const uint16_t yoe = static_cast<uint16_t>(y - era * 400);
  const uint16_t doy = ((153 * ((month + 12 * ((month < 3) ? 1 : 0)) - 2) + 2) / 5 + day - 1);
  const uint16_t doe = yoe - doy;
  const uint16_t weekday = (doe + era * 400 + 2) % 7;
  return static_cast<uint8_t>((weekday + 6) % 7 + 1);
}
