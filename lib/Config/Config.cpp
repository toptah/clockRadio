#include "Config.h"

#include <ArduinoJson.h>
#include <FS.h>
#include <LittleFS.h>

namespace {
constexpr const char* kConfigPath = "/config.json";

String readString(const JsonVariantConst& value, const char* fallback) {
  if (value.is<const char*>()) {
    return String(value.as<const char*>());
  }
  if (value.is<String>()) {
    return value.as<String>();
  }
  return String(fallback);
}

uint8_t parseAddress(const String& value) {
  if (value.startsWith("0x") || value.startsWith("0X")) {
    return static_cast<uint8_t>(strtoul(value.c_str(), nullptr, 16));
  }
  return static_cast<uint8_t>(value.toInt());
}
}  // namespace

void Config::setup() {
  if (!LittleFS.begin(true)) {
    Serial.println("Failed to initialize LittleFS");
    return;
  }
  load();
}

void Config::loop() {
}

bool Config::load() {
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS init failed during config load");
    return false;
  }

  File file = LittleFS.open(kConfigPath, "r");
  if (!file) {
    Serial.println("Config file not found, using defaults");
    factoryReset();
    return false;
  }

  DynamicJsonDocument doc(2048);
  DeserializationError error = deserializeJson(doc, file);
  file.close();

  if (error) {
    Serial.println("Failed to parse config.json");
    factoryReset();
    return false;
  }

  hostname_ = readString(doc["hostname"], "radiowecker");
  wifiSsid_ = readString(doc["wifi"]["ssid"], "");
  wifiPassword_ = readString(doc["wifi"]["password"], "");
  timezone_ = readString(doc["time"]["timezone"], "Europe/Berlin");
  ntpServer_ = readString(doc["time"]["ntp"], "pool.ntp.org");
  displayBrightness_ = doc["display"]["brightness"].as<uint8_t>();
  audioVolume_ = doc["audio"]["volume"].as<uint8_t>();
  radioVolume_ = doc["audio"]["radio_volume"].as<uint8_t>();
  sleepTimeout_ = doc["display"]["timeout"].as<uint16_t>();
  displayType_ = readString(doc["display"]["type"], "lcd2004");
  displayI2cAddress_ = parseAddress(readString(doc["display"]["i2c_address"], "0x27"));
  displayBacklight_ = doc["display"]["backlight"].as<bool>();

  alarms_.clear();
  if (doc["alarms"].is<JsonArray>()) {
    for (const JsonVariant alarm : doc["alarms"].as<JsonArray>()) {
      AlarmConfig entry;
      entry.enabled = alarm["enabled"].as<bool>();
      entry.time = readString(alarm["time"], "07:00");
      if (alarm["days"].is<JsonArray>()) {
        for (const JsonVariant day : alarm["days"].as<JsonArray>()) {
          entry.days.push_back(day.as<uint8_t>());
        }
      }
      alarms_.push_back(entry);
    }
  }

  return true;
}

bool Config::save() {
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS init failed during config save");
    return false;
  }

  File file = LittleFS.open(kConfigPath, "w");
  if (!file) {
    Serial.println("Failed to open config file for writing");
    return false;
  }

  DynamicJsonDocument doc(2048);
  doc["hostname"] = hostname_.c_str();
  doc["wifi"]["ssid"] = wifiSsid_.c_str();
  doc["wifi"]["password"] = wifiPassword_.c_str();
  doc["time"]["timezone"] = timezone_.c_str();
  doc["time"]["ntp"] = ntpServer_.c_str();
  doc["display"]["brightness"] = displayBrightness_;
  doc["display"]["type"] = displayType_.c_str();
  doc["display"]["i2c_address"] = String("0x") + String(displayI2cAddress_, HEX);
  doc["display"]["backlight"] = displayBacklight_;
  doc["display"]["timeout"] = sleepTimeout_;
  doc["audio"]["volume"] = audioVolume_;
  doc["audio"]["radio_volume"] = radioVolume_;

  JsonArray alarms = doc.createNestedArray("alarms");
  for (const auto& alarm : alarms_) {
    JsonObject entry = alarms.createNestedObject();
    entry["enabled"] = alarm.enabled;
    entry["time"] = alarm.time.c_str();
    JsonArray days = entry.createNestedArray("days");
    for (const auto day : alarm.days) {
      days.add(day);
    }
  }

  const bool written = serializeJson(doc, file) > 0;
  file.close();
  return written;
}

void Config::factoryReset() {
  hostname_ = "radiowecker";
  wifiSsid_ = "";
  wifiPassword_ = "";
  timezone_ = "Europe/Berlin";
  ntpServer_ = "pool.ntp.org";
  displayBrightness_ = 120;
  audioVolume_ = 18;
  radioVolume_ = 18;
  sleepTimeout_ = 300;
  displayType_ = "lcd2004";
  displayI2cAddress_ = 0x27;
  displayBacklight_ = true;
  alarms_.clear();
  alarms_.push_back(AlarmConfig{true, "07:00", {1, 2, 3, 4, 5}});
  save();
}

String Config::hostname() const {
  return hostname_;
}

void Config::setHostname(const String& hostname) {
  hostname_ = hostname;
}

String Config::wifiSsid() const {
  return wifiSsid_;
}

void Config::setWifiSsid(const String& ssid) {
  wifiSsid_ = ssid;
}

String Config::wifiPassword() const {
  return wifiPassword_;
}

void Config::setWifiPassword(const String& password) {
  wifiPassword_ = password;
}

String Config::timezone() const {
  return timezone_;
}

void Config::setTimezone(const String& timezone) {
  timezone_ = timezone;
}

String Config::ntpServer() const {
  return ntpServer_;
}

void Config::setNtpServer(const String& server) {
  ntpServer_ = server;
}

uint8_t Config::displayBrightness() const {
  return displayBrightness_;
}

void Config::setDisplayBrightness(uint8_t brightness) {
  displayBrightness_ = brightness;
}

uint8_t Config::audioVolume() const {
  return audioVolume_;
}

void Config::setAudioVolume(uint8_t volume) {
  audioVolume_ = volume;
}

uint8_t Config::radioVolume() const {
  return radioVolume_;
}

void Config::setRadioVolume(uint8_t volume) {
  radioVolume_ = volume;
}

uint16_t Config::sleepTimeout() const {
  return sleepTimeout_;
}

void Config::setSleepTimeout(uint16_t timeout) {
  sleepTimeout_ = timeout;
}

String Config::displayType() const {
  return displayType_;
}

void Config::setDisplayType(const String& type) {
  displayType_ = type;
}

uint8_t Config::displayI2cAddress() const {
  return displayI2cAddress_;
}

void Config::setDisplayI2cAddress(uint8_t address) {
  displayI2cAddress_ = address;
}

bool Config::displayBacklight() const {
  return displayBacklight_;
}

void Config::setDisplayBacklight(bool enabled) {
  displayBacklight_ = enabled;
}

bool Config::alarmEnabled() const {
  return !alarms_.empty() && alarms_.front().enabled;
}

int Config::alarmHour() const {
  if (alarms_.empty()) {
    return 7;
  }
  const String timeText = alarms_.front().time;
  return timeText.substring(0, 2).toInt();
}

int Config::alarmMinute() const {
  if (alarms_.empty()) {
    return 0;
  }
  const String timeText = alarms_.front().time;
  return timeText.substring(3, 5).toInt();
}

const std::vector<Config::AlarmConfig>& Config::alarms() const {
  return alarms_;
}

void Config::setAlarms(const std::vector<AlarmConfig>& alarms) {
  alarms_ = alarms;
}
