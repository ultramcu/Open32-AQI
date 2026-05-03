#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "config.h"
#include "sensor_data.h"
#include "web_ui.h"

static WebServer server(80);

static const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>OPEN32-AQI Station</title>
<style>
  * { margin: 0; padding: 0; box-sizing: border-box; }
  body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif;
         background: #1a1a2e; color: #eee; min-height: 100vh; padding: 20px; }
  h1 { text-align: center; margin-bottom: 20px; font-size: 1.5em; color: #e94560; }
  .grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
          gap: 16px; max-width: 900px; margin: 0 auto; }
  .card { background: #16213e; border-radius: 12px; padding: 20px;
          box-shadow: 0 4px 12px rgba(0,0,0,0.3); }
  .card h2 { font-size: 1em; margin-bottom: 12px;
             text-transform: uppercase; letter-spacing: 1px; color: #e94560; }
  .row { display: flex; justify-content: space-between; padding: 6px 0;
         border-bottom: 1px solid #0f3460; }
  .row:last-child { border-bottom: none; }
  .label { color: #a0a0b0; }
  .val { font-weight: 600; }
  .aqi-badge { text-align: center; font-size: 3em; font-weight: 700;
               padding: 20px; border-radius: 12px; margin-bottom: 8px; }
  .aqi-sub { text-align: center; font-size: 1em; color: #a0a0b0; margin-bottom: 4px; }
  .aqi-level { text-align: center; font-size: 1.1em; font-weight: 600; }
  .status { text-align: center; font-size: 0.8em; color: #555; margin-top: 20px; }
  .err { color: #e74c3c; }
</style>
</head>
<body>
<h1>OPEN32-AQI Air Quality Station</h1>
<div class="grid">
  <div class="card">
    <h2>Air Quality Index (US EPA)</h2>
    <div id="aqi-badge" class="aqi-badge">--</div>
    <div id="aqi-sub" class="aqi-sub">Loading...</div>
    <div id="aqi-level" class="aqi-level"></div>
  </div>
  <div class="card">
    <h2>Particulate Matter</h2>
    <div class="row"><span class="label">PM1.0</span><span class="val" id="pm1">--</span></div>
    <div class="row"><span class="label">PM2.5</span><span class="val" id="pm25">--</span></div>
    <div class="row"><span class="label">PM4.0</span><span class="val" id="pm4">--</span></div>
    <div class="row"><span class="label">PM10</span><span class="val" id="pm10">--</span></div>
  </div>
</div>
<div class="status">Auto-refresh every 2s | <span id="uptime"></span></div>
<script>
var aqiColors = {
  green:'#27ae60', yellow:'#f1c40f', orange:'#e67e22',
  red:'#e74c3c', purple:'#8e44ad', maroon:'#6c1f1f', gray:'#555'
};
function fmt(v, unit, ok) {
  if (!ok) return '<span class="err">N/A</span>';
  return v.toFixed(1) + ' ' + unit;
}
function update() {
  fetch('/api/data').then(r => r.json()).then(d => {
    document.getElementById('pm1').innerHTML = fmt(d.pm1_0, 'ug/m3', d.sps30_ok);
    document.getElementById('pm25').innerHTML = fmt(d.pm2_5, 'ug/m3', d.sps30_ok);
    document.getElementById('pm4').innerHTML = fmt(d.pm4_0, 'ug/m3', d.sps30_ok);
    document.getElementById('pm10').innerHTML = fmt(d.pm10, 'ug/m3', d.sps30_ok);
    var badge = document.getElementById('aqi-badge');
    var sub = document.getElementById('aqi-sub');
    var level = document.getElementById('aqi-level');
    if (d.sps30_ok) {
      badge.textContent = d.aqi;
      badge.style.background = aqiColors[d.aqi_color] || '#555';
      badge.style.color = '#fff';
      sub.textContent = 'PM2.5: ' + d.pm2_5.toFixed(1) + ' ug/m3';
      level.textContent = d.aqi_level;
      level.style.color = aqiColors[d.aqi_color] || '#fff';
    } else {
      badge.textContent = '--';
      badge.style.background = '#333';
      badge.style.color = '#888';
      sub.textContent = 'Sensor not available';
      level.textContent = '';
    }
    document.getElementById('uptime').textContent = 'Uptime: ' + d.uptime + 's';
  }).catch(function() {});
}
setInterval(update, 2000);
update();
</script>
</body>
</html>
)rawliteral";

static void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

static void handleApiData() {
  char json[512];
  snprintf(json, sizeof(json),
    "{\"pm1_0\":%.1f,\"pm2_5\":%.1f,\"pm4_0\":%.1f,\"pm10\":%.1f,"
    "\"sps30_ok\":%s,"
    "\"aqi\":%d,\"aqi_level\":\"%s\",\"aqi_color\":\"%s\","
    "\"uptime\":%lu}",
    data.pm1_0, data.pm2_5, data.pm4_0, data.pm10,
    data.sps30_ok ? "true" : "false",
    data.aqi, data.aqi_level ? data.aqi_level : "N/A",
    data.aqi_color ? data.aqi_color : "gray",
    millis() / 1000);
  server.send(200, "application/json", json);
}

void webserverInit() {
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print("[WiFi] AP started, IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/api/data", handleApiData);
  server.begin();
  Serial.println("[Web] Server started on port 80");
}

void webserverHandle() {
  server.handleClient();
}
