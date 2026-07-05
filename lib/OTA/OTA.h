#pragma once

#include <Arduino.h>

class OTA {
public:
  static OTA& instance() {
    static OTA instance;
    return instance;
  }

  OTA(const OTA&) = delete;
  OTA& operator=(const OTA&) = delete;

  void setup();
  void loop();

  void setPassword(const String& password);
  void setHostname(const String& hostname);
  bool isEnabled() const;

private:
  OTA() = default;

  void configureCallbacks();
  void printStatus(const String& message) const;

  bool enabled_{false};
  String hostname_{"radiowecker"};
  String password_;
};
