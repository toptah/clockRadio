#include "OTA.h"

#include <ArduinoOTA.h>

#include "Config.h"

namespace {
void onStart(ota_error_t error) {
  if (error == OTA_AUTH_ERROR) {
    Serial.println("OTA auth failed");
  } else if (error == OTA_BEGIN_ERROR) {
    Serial.println("OTA begin failed");
  } else if (error == OTA_CONNECT_ERROR) {
    Serial.println("OTA connect failed");
  } else if (error == OTA_RECEIVE_ERROR) {
    Serial.println("OTA receive failed");
  } else {
    Serial.println("OTA start failed");
  }
}

void onProgress(unsigned int progress, unsigned int total) {
  const unsigned int percent = (progress / (total > 0 ? total : 1)) * 100;
  Serial.printf("OTA progress: %u%%\n", percent);
}

void onEnd() {
  Serial.println("OTA finished successfully");
}

void onError(ota_error_t error) {
  if (error == OTA_AUTH_ERROR) {
    Serial.println("OTA error: auth failed");
  } else if (error == OTA_BEGIN_ERROR) {
    Serial.println("OTA error: begin failed");
  } else if (error == OTA_CONNECT_ERROR) {
    Serial.println("OTA error: connect failed");
  } else if (error == OTA_RECEIVE_ERROR) {
    Serial.println("OTA error: receive failed");
  } else {
    Serial.println("OTA error: unknown");
  }
}
}  // namespace

void OTA::setup() {
  hostname_ = Config::instance().hostname();
  if (hostname_.isEmpty()) {
    hostname_ = "radiowecker";
  }

  ArduinoOTA.setHostname(hostname_.c_str());
  if (!password_.isEmpty()) {
    ArduinoOTA.setPassword(password_.c_str());
  }

  configureCallbacks();
  ArduinoOTA.begin();
  enabled_ = true;
  printStatus("OTA ready");
}

void OTA::loop() {
  if (!enabled_) {
    return;
  }
  ArduinoOTA.handle();
}

void OTA::setPassword(const String& password) {
  password_ = password;
}

void OTA::setHostname(const String& hostname) {
  hostname_ = hostname;
}

bool OTA::isEnabled() const {
  return enabled_;
}

void OTA::configureCallbacks() {
  ArduinoOTA.onStart([]() {
    Serial.println("OTA update started");
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    const unsigned int percent = total > 0 ? (progress / total) * 100 : 0;
    Serial.printf("OTA progress: %u%%\n", percent);
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("OTA finished successfully");
  });

  ArduinoOTA.onError([](ota_error_t error) {
    if (error == OTA_AUTH_ERROR) {
      Serial.println("OTA error: auth failed");
    } else if (error == OTA_BEGIN_ERROR) {
      Serial.println("OTA error: begin failed");
    } else if (error == OTA_CONNECT_ERROR) {
      Serial.println("OTA error: connect failed");
    } else if (error == OTA_RECEIVE_ERROR) {
      Serial.println("OTA error: receive failed");
    } else {
      Serial.println("OTA error: unknown");
    }
  });
}

void OTA::printStatus(const String& message) const {
  Serial.println("[OTA] " + message);
}
