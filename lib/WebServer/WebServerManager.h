#pragma once

#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>

class WebServerManager {
public:
  static WebServerManager& instance() {
    static WebServerManager instance;
    return instance;
  }

  WebServerManager(const WebServerManager&) = delete;
  WebServerManager& operator=(const WebServerManager&) = delete;

  void setup();
  void loop();

private:
  WebServerManager() = default;

  void registerRoutes();
  void setupStaticFiles();
  String buildPage(const String& title, const String& body) const;
  String buildStatusPage() const;
  String buildAlarmsPage() const;
  String buildAlarmEditPage() const;
  String buildSettingsPage() const;
  String buildWifiPage() const;
  String escapeHtml(const String& value) const;
  bool saveConfigFromRequest(AsyncWebServerRequest* request);
  void handleApiStatus(AsyncWebServerRequest* request);
  void handleApiSave(AsyncWebServerRequest* request);
  void handleApiAlarms(AsyncWebServerRequest* request);

  AsyncWebServer server_{80};
  bool initialized_{false};
};
