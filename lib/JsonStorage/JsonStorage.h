#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

class JsonStorage {
public:
  static JsonStorage& instance() {
    static JsonStorage instance;
    return instance;
  }

  JsonStorage(const JsonStorage&) = delete;
  JsonStorage& operator=(const JsonStorage&) = delete;

  bool readJsonFile(const char* path, JsonDocument& doc);
  bool writeJsonFile(const char* path, const JsonDocument& doc);

private:
  JsonStorage() = default;
};
