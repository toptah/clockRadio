#include "WebServerManager.h"

#include <ArduinoJson.h>

#include "Config.h"
#include "WifiManager.h"

namespace {
constexpr const char* kConfigPath = "/config.json";

String readBodyValue(AsyncWebServerRequest* request, const String& name) {
  if (request->hasParam(name, true)) {
    return request->getParam(name, true)->value();
  }
  if (request->hasParam(name, false)) {
    return request->getParam(name, false)->value();
  }
  return String();
}

String buildCss() {
  return R"css(
    :root{color-scheme:light dark;font-family:Segoe UI,Arial,sans-serif;background:#0f172a;color:#e2e8f0;}
    body{margin:0;padding:24px;background:linear-gradient(135deg,#020617,#1e293b);color:#e2e8f0;}
    .card{max-width:860px;margin:24px auto;background:rgba(15,23,42,.85);padding:24px;border-radius:16px;box-shadow:0 10px 30px rgba(0,0,0,.35);} 
    h1,h2{margin-top:0;}a{color:#38bdf8;text-decoration:none;}form{display:grid;gap:12px;}label{font-weight:600;}input,select,button{padding:10px;border-radius:10px;border:1px solid #334155;background:#0f172a;color:#fff;}button{background:#38bdf8;color:#082f49;font-weight:700;cursor:pointer;}button.secondary{background:#475569;} .row{display:grid;grid-template-columns:repeat(auto-fit,minmax(180px,1fr));gap:12px;} .status{padding:10px 12px;border-radius:10px;background:#1e293b;margin-bottom:12px;} .small{font-size:.9em;color:#94a3b8;} table{width:100%;border-collapse:collapse;}th,td{padding:8px 6px;border-bottom:1px solid #334155;text-align:left;} .pill{display:inline-block;padding:4px 8px;border-radius:999px;background:#0ea5e9;color:#082f49;font-size:.8em;font-weight:700;}
  )css";
}

String buildNav(const String& active) {
  return String("<nav><a href='/'>Status</a> | <a href='/alarms'>Wecker</a> | <a href='/alarm/edit'>Alarm bearbeiten</a> | <a href='/settings'>Einstellungen</a> | <a href='/wifi'>WLAN</a></nav>");
}
}  // namespace

void WebServerManager::setup() {
  if (initialized_) {
    return;
  }

  if (!LittleFS.begin(true)) {
    Serial.println("LittleFS init failed in WebServerManager");
  }

  registerRoutes();
  setupStaticFiles();
  server_.begin();
  initialized_ = true;
}

void WebServerManager::loop() {
  if (initialized_) {
    server_.cleanupClients();
  }
}

void WebServerManager::registerRoutes() {
  server_.on("/", HTTP_GET, [this](AsyncWebServerRequest* request) {
    request->send(200, "text/html; charset=utf-8", buildPage("Status", buildStatusPage()));
  });

  server_.on("/status", HTTP_GET, [this](AsyncWebServerRequest* request) {
    handleApiStatus(request);
  });

  server_.on("/alarms", HTTP_GET, [this](AsyncWebServerRequest* request) {
    request->send(200, "text/html; charset=utf-8", buildPage("Wecker", buildAlarmsPage()));
  });

  server_.on("/alarm/edit", HTTP_GET, [this](AsyncWebServerRequest* request) {
    request->send(200, "text/html; charset=utf-8", buildPage("Alarm bearbeiten", buildAlarmEditPage()));
  });

  server_.on("/settings", HTTP_GET, [this](AsyncWebServerRequest* request) {
    request->send(200, "text/html; charset=utf-8", buildPage("Einstellungen", buildSettingsPage()));
  });

  server_.on("/wifi", HTTP_GET, [this](AsyncWebServerRequest* request) {
    request->send(200, "text/html; charset=utf-8", buildPage("WLAN", buildWifiPage()));
  });

  server_.on("/api/save", HTTP_POST, [this](AsyncWebServerRequest* request) {
    handleApiSave(request);
  });

  server_.on("/api/alarms", HTTP_POST, [this](AsyncWebServerRequest* request) {
    handleApiAlarms(request);
  });
}

void WebServerManager::setupStaticFiles() {
  server_.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
}

String WebServerManager::buildPage(const String& title, const String& body) const {
  String html;
  html += "<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>";
  html += escapeHtml(title);
  html += "</title><style>";
  html += buildCss();
  html += "</style></head><body><div class='card'><h1>Radiowecker</h1>";
  html += buildNav(title);
  html += body;
  html += "</div><script>async function postJson(url,data){const r=await fetch(url,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(data)});return r.json();}</script></body></html>";
  return html;
}

String WebServerManager::buildStatusPage() const {
  const auto& config = Config::instance();
  String body;
  body += "<div class='status'><strong>Status</strong><div>Hostname: ";
  body += escapeHtml(config.hostname());
  body += "</div><div>WLAN: ";
  body += escapeHtml(config.wifiSsid().isEmpty() ? "nicht gespeichert" : config.wifiSsid());
  body += "</div><div>Zeitzone: ";
  body += escapeHtml(config.timezone());
  body += "</div></div>";
  body += "<p class='small'>Änderungen werden sofort in config.json gespeichert.</p>";
  return body;
}

String WebServerManager::buildAlarmsPage() const {
  const auto& alarms = Config::instance().alarms();
  String body;
  body += "<h2>Wecker</h2><table><tr><th>Aktiv</th><th>Zeit</th><th>Tage</th></tr>";
  for (size_t i = 0; i < alarms.size(); ++i) {
    body += "<tr><td>";
    body += alarms[i].enabled ? "<span class='pill'>an</span>" : "aus";
    body += "</td><td>";
    body += escapeHtml(alarms[i].time);
    body += "</td><td>";
    for (const auto day : alarms[i].days) {
      body += String(day) + " ";
    }
    body += "</td></tr>";
  }
  body += "</table>";
  return body;
}

String WebServerManager::buildAlarmEditPage() const {
  return String("<h2>Alarm bearbeiten</h2><form id='alarmForm'><div class='row'><label>Zeit<input name='time' value='07:00'></label><label>Aktiv<select name='enabled'><option value='1'>an</option><option value='0'>aus</option></select></label></div><label>Tage<input name='days' placeholder='1,2,3,4,5'></label><button type='submit'>Speichern</button></form><script>document.getElementById('alarmForm').addEventListener('submit',async e=>{e.preventDefault();const payload={time:e.target.time.value,enabled:e.target.enabled.value==='1',days:e.target.days.value.split(',').filter(Boolean).map(v=>Number(v))};await postJson('/api/alarms',payload);location.reload();});</script>");
}

String WebServerManager::buildSettingsPage() const {
  const auto& config = Config::instance();
  String body;
  body += "<h2>Grundeinstellungen</h2><form id='settingsForm'><div class='row'><label>Hostname<input name='hostname' value='";
  body += escapeHtml(config.hostname());
  body += "'></label><label>Zeitzone<input name='timezone' value='";
  body += escapeHtml(config.timezone());
  body += "'></label></div><div class='row'><label>Anzeige Helligkeit<input name='brightness' type='number' value='";
  body += String(config.displayBrightness());
  body += "'></label><label>Sleep Timeout<input name='timeout' type='number' value='";
  body += String(config.sleepTimeout());
  body += "'></label></div><button type='submit'>Speichern</button></form><script>document.getElementById('settingsForm').addEventListener('submit',async e=>{e.preventDefault();const payload={hostname:e.target.hostname.value,timezone:e.target.timezone.value,brightness:Number(e.target.brightness.value),timeout:Number(e.target.timeout.value)};await postJson('/api/save',payload);location.reload();});</script>";
  return body;
}

String WebServerManager::buildWifiPage() const {
  const auto& config = Config::instance();
  String body;
  body += "<h2>WLAN ändern</h2><form id='wifiForm'><div class='row'><label>SSID<input name='ssid' value='";
  body += escapeHtml(config.wifiSsid());
  body += "'></label><label>Passwort<input name='password' type='password' value='";
  body += escapeHtml(config.wifiPassword());
  body += "'></label></div><button type='submit'>Speichern</button></form><script>document.getElementById('wifiForm').addEventListener('submit',async e=>{e.preventDefault();const payload={ssid:e.target.ssid.value,password:e.target.password.value};await postJson('/api/save',payload);location.reload();});</script>";
  return body;
}

String WebServerManager::escapeHtml(const String& value) const {
  String escaped = value;
  escaped.replace("&", "&amp;");
  escaped.replace("<", "&lt;");
  escaped.replace(">", "&gt;");
  escaped.replace("\"", "&quot;");
  return escaped;
}

bool WebServerManager::saveConfigFromRequest(AsyncWebServerRequest* request) {
  auto& config = Config::instance();
  if (request->hasParam("hostname", true) || request->hasParam("hostname", false)) {
    config.setHostname(readBodyValue(request, "hostname"));
  }
  if (request->hasParam("timezone", true) || request->hasParam("timezone", false)) {
    config.setTimezone(readBodyValue(request, "timezone"));
  }
  if (request->hasParam("brightness", true) || request->hasParam("brightness", false)) {
    config.setDisplayBrightness(readBodyValue(request, "brightness").toInt());
  }
  if (request->hasParam("timeout", true) || request->hasParam("timeout", false)) {
    config.setSleepTimeout(readBodyValue(request, "timeout").toInt());
  }
  if (request->hasParam("ssid", true) || request->hasParam("ssid", false)) {
    config.setWifiSsid(readBodyValue(request, "ssid"));
  }
  if (request->hasParam("password", true) || request->hasParam("password", false)) {
    config.setWifiPassword(readBodyValue(request, "password"));
  }
  return config.save();
}

void WebServerManager::handleApiStatus(AsyncWebServerRequest* request) {
  String payload = "{\"hostname\":\"" + escapeHtml(Config::instance().hostname()) + "\",\"wifi\":\"" + escapeHtml(Config::instance().wifiSsid()) + "\"}";
  request->send(200, "application/json", payload);
}

void WebServerManager::handleApiSave(AsyncWebServerRequest* request) {
  if (saveConfigFromRequest(request)) {
    request->send(200, "application/json", "{\"ok\":true}");
  } else {
    request->send(500, "application/json", "{\"ok\":false}");
  }
}

void WebServerManager::handleApiAlarms(AsyncWebServerRequest* request) {
  auto& config = Config::instance();
  auto alarms = config.alarms();
  if (alarms.empty()) {
    alarms.emplace_back();
  }
  Config::AlarmConfig alarm;
  alarm.enabled = readBodyValue(request, "enabled") == "1" || readBodyValue(request, "enabled") == "true";
  alarm.time = readBodyValue(request, "time");
  if (request->hasParam("days", true) || request->hasParam("days", false)) {
    String daysValue = readBodyValue(request, "days");
    alarm.days.clear();
    int start = 0;
    while (start <= daysValue.length()) {
      int comma = daysValue.indexOf(',', start);
      String part = (comma >= 0) ? daysValue.substring(start, comma) : daysValue.substring(start);
      part.trim();
      if (!part.isEmpty()) {
        alarm.days.push_back(static_cast<uint8_t>(part.toInt()));
      }
      if (comma < 0) {
        break;
      }
      start = comma + 1;
    }
  }
  alarms[0] = alarm;
  config.setAlarms(alarms);
  if (config.save()) {
    request->send(200, "application/json", "{\"ok\":true}");
  } else {
    request->send(500, "application/json", "{\"ok\":false}");
  }
}
