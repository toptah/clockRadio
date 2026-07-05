#pragma once

#include <Arduino.h>
#include <vector>

#include "Config.h"

class AlarmManager {
public:
  struct Alarm {
    bool active{false};
    String time{"07:00"};
    std::vector<uint8_t> days{};
    String name{"Alarm"};
    String radioStation{""};
    uint8_t volume{18};
    uint8_t snoozeMinutes{5};
  };

  static AlarmManager& instance() {
    static AlarmManager instance;
    return instance;
  }

  AlarmManager(const AlarmManager&) = delete;
  AlarmManager& operator=(const AlarmManager&) = delete;

  void setup();
  void loop();

  bool addAlarm(const Alarm& alarm);
  bool removeAlarm(size_t index);
  bool enableAlarm(size_t index);
  bool disableAlarm(size_t index);
  const Alarm* nextAlarm() const;
  const Alarm* alarmToday() const;
  const Alarm* alarmTomorrow() const;
  const Alarm* alarmIn12Hours() const;
  const Alarm* alarmIn24Hours() const;
  bool isAlarmNow() const;
  bool isEnabled() const;
  const std::vector<Alarm>& alarms() const;

private:
  AlarmManager() = default;

  static Alarm fromConfigAlarm(const Config::AlarmConfig& configAlarm);
  static Config::AlarmConfig toConfigAlarm(const Alarm& alarm);

  void persistAlarms();
  void loadAlarms();
  bool matchesDay(const Alarm& alarm, uint8_t dayOfWeek) const;
  bool isAlarmDue(const Alarm& alarm, uint8_t hour, uint8_t minute, uint8_t dayOfWeek) const;
  uint8_t dayOfWeekFromDate(uint8_t day, uint8_t month, uint16_t year) const;

  bool enabled_{false};
  std::vector<Alarm> alarms_{};
};
