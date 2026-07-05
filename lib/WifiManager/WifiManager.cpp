#include "WifiManager.h"

#include <FS.h>
#include <LittleFS.h>
#include <WiFi.h>

#include "Config.h"
#include "Display.h"

namespace {
constexpr const char* kCredentialFile = "/wifi_credentials.dat";
constexpr const char* kEncryptionKey = "RadioweckerV1";
constexpr uint32_t kConnectionTimeoutMs = 20000;
constexpr uint32_t kScanIntervalMs = 10000;

void xorTransform(String& value) {
  const size_t keyLength = strlen(kEncryptionKey);
  for (size_t i = 0; i < value.length(); ++i) {
    value[i] = static_cast<char>(value[i] ^ kEncryptionKey[i % keyLength]);
  }
}
}  // namespace

void WifiManager::setup() {
  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS init failed in WifiManager");
  }

  accessPointSsid_ = "RadioWecker-" + WiFi.macAddress().substring(9, 17);
  accessPointSsid_.replace(":", "");
  accessPointSsid_.toUpperCase();

  server_.on("/", [this]() { handleRoot(); });
  server_.on("/save", HTTP_POST, [this]() { handleSave(); });
  server_.onNotFound([this]() { handleNotFound(); });

  String ssid;
  String password;
  credentialsLoaded_ = loadStoredCredentials(ssid, password);
  if (credentialsLoaded_) {
    storedSsid_ = ssid;
    storedPassword_ = password;
    startConnectionAttempt();
  } else {
    startAccessPoint();
  }
}

void WifiManager::loop() {
  if (portalActive_) {
    dnsServer_.processNextRequest();
    server_.handleClient();
  }

  if (state_ == State::kConnecting && millis() - connectStartedAt_ > kConnectionTimeoutMs) {
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi connect timeout, falling back to AP mode");
      lastError_ = "Connection timed out";
      startAccessPoint();
    }
  }

  if (state_ == State::kAccessPoint && !scanRequested_) {
    refreshScanResults();
    scanRequested_ = true;
  }

  if (state_ == State::kConnected && !connected_) {
    connected_ = true;
    Display::instance().currentDisplay().showWifiStatus(true);
  }

  if (state_ != State::kConnected && connected_) {
    connected_ = false;
    Display::instance().currentDisplay().showWifiStatus(false);
  }

  if (WiFi.status() == WL_CONNECTED) {
    if (state_ != State::kConnected) {
      state_ = State::kConnected;
      portalActive_ = false;
      Serial.println("WiFi connected");
      Display::instance().currentDisplay().showWifiStatus(true);
    }
  } else if (state_ == State::kConnected) {
    state_ = State::kConnecting;
    Display::instance().currentDisplay().showWifiStatus(false);
  }

  if (millis() - lastScanAt_ > kScanIntervalMs && state_ == State::kAccessPoint) {
    refreshScanResults();
  }
}

bool WifiManager::isConnected() const {
  return connected_;
}

void WifiManager::startAccessPoint() {
  state_ = State::kAccessPoint;
  portalActive_ = true;
  scanRequested_ = false;

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(accessPointSsid_.c_str(), "12345678");
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));

  dnsServer_.start(53, "*", WiFi.softAPIP());
  server_.begin();

  lastError_ = "Please configure Wi-Fi";
  Serial.println("WiFi AP started: " + accessPointSsid_);
  Display::instance().currentDisplay().showWifiStatus(false);
}

void WifiManager::startConnectionAttempt() {
  state_ = State::kConnecting;
  portalActive_ = false;
  connectStartedAt_ = millis();
  WiFi.mode(WIFI_STA);
  WiFi.begin(storedSsid_.c_str(), storedPassword_.c_str());
  WiFi.setAutoReconnect(true);
  Serial.println("Connecting to stored WiFi: " + storedSsid_);
}

bool WifiManager::loadStoredCredentials(String& ssid, String& password) {
  File file = LittleFS.open(kCredentialFile, "r");
  if (!file) {
    return false;
  }

  String encrypted = file.readString();
  file.close();
  if (encrypted.length() < 2) {
    return false;
  }

  xorTransform(encrypted);
  int split = encrypted.indexOf('\n');
  if (split <= 0) {
    return false;
  }

  ssid = encrypted.substring(0, split);
  password = encrypted.substring(split + 1);
  return !ssid.isEmpty();
}

bool WifiManager::saveStoredCredentials(const String& ssid, const String& password) {
  String payload = ssid + "\n" + password;
  xorTransform(payload);

  File file = LittleFS.open(kCredentialFile, "w");
  if (!file) {
    return false;
  }

  file.print(payload);
  file.close();
  return true;
}

void WifiManager::clearStoredCredentials() {
  if (LittleFS.exists(kCredentialFile)) {
    LittleFS.remove(kCredentialFile);
  }
}

void WifiManager::handleRoot() {
  server_.send(200, "text/html; charset=utf-8", buildHtmlPage());
}

void WifiManager::handleSave() {
  String ssid = server_.arg("ssid");
  String password = server_.arg("password");

  if (ssid.length() == 0) {
    lastError_ = "Please select a network";
    server_.send(400, "text/html; charset=utf-8", buildHtmlPage());
    return;
  }

  if (saveStoredCredentials(ssid, password)) {
    storedSsid_ = ssid;
    storedPassword_ = password;
    credentialsLoaded_ = true;
    server_.send(200, "text/html; charset=utf-8", "<html><body><h1>Saved</h1><p>Restarting...</p></body></html>");
    delay(1000);
    ESP.restart();
    return;
  }

  lastError_ = "Could not save credentials";
  server_.send(500, "text/html; charset=utf-8", buildHtmlPage());
}

void WifiManager::handleNotFound() {
  handleRoot();
}

String WifiManager::buildHtmlPage() const {
  String html = "<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>RadioWecker WiFi Setup</title><style>body{font-family:Arial,sans-serif;padding:20px;background:#111;color:#eee}h1{color:#4fd1ff}input,select,button{width:100%;padding:10px;margin:8px 0;border-radius:8px;border:1px solid #444;background:#222;color:#fff}button{background:#4fd1ff;color:#04233a;font-weight:bold}small{color:#aaa}</style></head><body>";
  html += "<h1>RadioWecker Setup</h1>";
  html += "<p>Choose a Wi-Fi network and enter the password.</p>";
  if (!lastError_.isEmpty()) {
    html += "<p style='color:#ff9a9a'>" + escapeHtml(lastError_) + "</p>";
  }
  html += "<form method='post' action='/save'><label>WLAN</label><select name='ssid'>";
  if (scanResults_.empty()) {
    html += "<option value=''>Scanning...</option>";
  } else {
    for (const String& network : scanResults_) {
      html += "<option value='" + escapeHtml(network) + "'>" + escapeHtml(network) + "</option>";
    }
  }
  html += "</select><label>Password</label><input type='password' name='password' placeholder='Password'><button type='submit'>Save and Restart</button></form><small>AP: " + escapeHtml(accessPointSsid_) + "<br>Password: 12345678</small></body></html>";
  return html;
}

String WifiManager::escapeHtml(const String& value) const {
  String escaped = value;
  escaped.replace("&", "&amp;");
  escaped.replace("<", "&lt;");
  escaped.replace(">", "&gt;");
  escaped.replace("\"", "&quot;");
  return escaped;
}

void WifiManager::refreshScanResults() {
  int8_t scanCount = WiFi.scanNetworks(true);
  if (scanCount == WIFI_SCAN_FAILED) {
    scanResults_.clear();
    return;
  }

  scanResults_.clear();
  if (scanCount <= 0) {
    scanResults_.push_back("No networks found");
    return;
  }

  for (int i = 0; i < scanCount; ++i) {
    scanResults_.push_back(WiFi.SSID(i));
  }
  lastScanAt_ = millis();
}

void WifiManager::updateStatus() {
  if (state_ == State::kConnected) {
    Display::instance().currentDisplay().showWifiStatus(true);
  } else {
    Display::instance().currentDisplay().showWifiStatus(false);
  }
}
