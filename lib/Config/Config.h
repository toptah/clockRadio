#pragma once

#include <Arduino.h>
#include <vector>

class Config {
public:
  struct AlarmConfig {
    bool enabled{false};
    String time{"07:00"};
    std::vector<uint8_t> days{};
  };

  static Config& instance() {
    static Config instance;
    return instance;
  }

  Config(const Config&) = delete;
  Config& operator=(const Config&) = delete;

  void setup();
  void loop();

  bool load();
  bool save();
  void factoryReset();

  String hostname() const;
  void setHostname(const String& hostname);
  String wifiSsid() const;
  void setWifiSsid(const String& ssid);
  String wifiPassword() const;
  void setWifiPassword(const String& password);
  String timezone() const;
  void setTimezone(const String& timezone);
  String ntpServer() const;
  void setNtpServer(const String& server);
  uint8_t displayBrightness() const;
  void setDisplayBrightness(uint8_t brightness);
  uint8_t audioVolume() const;
  void setAudioVolume(uint8_t volume);
  uint8_t radioVolume() const;
  void setRadioVolume(uint8_t volume);
  uint16_t sleepTimeout() const;
  void setSleepTimeout(uint16_t timeout);
  String displayType() const;
  void setDisplayType(const String& type);
  uint8_t displayI2cAddress() const;
  void setDisplayI2cAddress(uint8_t address);
  bool displayBacklight() const;
  void setDisplayBacklight(bool enabled);
  bool alarmEnabled() const;
  int alarmHour() const;
  int alarmMinute() const;
  const std::vector<AlarmConfig>& alarms() const;
  void setAlarms(const std::vector<AlarmConfig>& alarms);

private:
  Config() = default;

  String hostname_{"radiowecker"};
  String wifiSsid_{""};
  String wifiPassword_{""};
  String timezone_{"Europe/Berlin"};
  String ntpServer_{"pool.ntp.org"};
  uint8_t displayBrightness_{120};
  uint8_t audioVolume_{18};
  uint8_t radioVolume_{18};
  uint16_t sleepTimeout_{300};
  String displayType_{"lcd2004"};
  uint8_t displayI2cAddress_{0x27};
  bool displayBacklight_{true};
  std::vector<AlarmConfig> alarms_{};
};
