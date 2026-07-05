#pragma once

#include <Arduino.h>

class Settings {
public:
  static Settings& instance() {
    static Settings instance;
    return instance;
  }

  Settings(const Settings&) = delete;
  Settings& operator=(const Settings&) = delete;

  void setup();
  void loop();

private:
  Settings() = default;
};
