#include <Arduino.h>

#include "Config.h"
#include "Display.h"
#include "WifiManager.h"
#include "OTA.h"
#include "TimeManager.h"
#include "AlarmManager.h"
#include "Audio.h"
#include "WebServerManager.h"

void setup() {
  Config::instance().setup();
  WifiManager::instance().setup();
  OTA::instance().setup();
  TimeManager::instance().setup();
  Display::instance().setup();
  AlarmManager::instance().setup();
  Audio::instance().setup();
  WebServerManager::instance().setup();
}

void loop() {
  WifiManager::instance().loop();
  OTA::instance().loop();
  TimeManager::instance().loop();
  AlarmManager::instance().loop();
  Display::instance().loop();
  Audio::instance().loop();
  WebServerManager::instance().loop();
}
