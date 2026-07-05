#pragma once

#include <Arduino.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <functional>
#include <vector>

class WifiManager {
public:
  static WifiManager& instance() {
    static WifiManager instance;
    return instance;
  }

  WifiManager(const WifiManager&) = delete;
  WifiManager& operator=(const WifiManager&) = delete;

  void setup();
  void loop();
  bool isConnected() const;

private:
  enum class State {
    kBooting,
    kConnecting,
    kConnected,
    kAccessPoint
  };

  WifiManager() = default;

  void startAccessPoint();
  void startConnectionAttempt();
  bool loadStoredCredentials(String& ssid, String& password);
  bool saveStoredCredentials(const String& ssid, const String& password);
  void clearStoredCredentials();
  void handleRoot();
  void handleSave();
  void handleNotFound();
  String buildHtmlPage() const;
  String escapeHtml(const String& value) const;
  void refreshScanResults();
  void updateStatus();

  State state_{State::kBooting};
  bool connected_{false};
  bool portalActive_{false};
  bool credentialsLoaded_{false};
  bool scanRequested_{false};
  unsigned long connectStartedAt_{0};
  unsigned long lastScanAt_{0};
  String accessPointSsid_;
  String storedSsid_;
  String storedPassword_;
  String lastError_;
  WebServer server_;
  DNSServer dnsServer_;
  std::vector<String> scanResults_;
};
