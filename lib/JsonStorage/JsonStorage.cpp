#include "JsonStorage.h"

#include <FS.h>
#include <LittleFS.h>

bool JsonStorage::readJsonFile(const char* path, JsonDocument& doc) {
  if (!LittleFS.begin(true)) {
    return false;
  }

  File file = LittleFS.open(path, "r");
  if (!file) {
    return false;
  }

  DeserializationError error = deserializeJson(doc, file);
  file.close();
  return !error;
}

bool JsonStorage::writeJsonFile(const char* path, const JsonDocument& doc) {
  if (!LittleFS.begin(true)) {
    return false;
  }

  File file = LittleFS.open(path, "w");
  if (!file) {
    return false;
  }

  bool result = serializeJson(doc, file) > 0;
  file.close();
  return result;
}
