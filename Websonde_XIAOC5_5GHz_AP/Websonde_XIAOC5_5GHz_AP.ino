#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"
#include "gps.h"

// Built-in Battery Voltage Sensing on Seeed XIAO ESP32-C5
#define BAT_VOLT_PIN       6   // Internal 1:2 battery voltage divider
#define BAT_VOLT_PIN_EN    26  // Must be driven HIGH to read battery
#define CALIBRATION_FACTOR 1.00

// Custom IP address for the Sonde's Access Point (Default: http://192.168.4.1)
IPAddress apIP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

WebServer server(80);

// Calculates 5 GHz center frequency in MHz from channel number
int get5GHzFrequencyMHz() {
  int channel = WiFi.channel();
  if (channel >= 32 && channel <= 177) {
    return 5000 + (channel * 5);
  }
  return 0;
}

float getBatteryVoltage() {
  uint32_t totalMv = 0;
  for (int i = 0; i < 16; i++) {
    totalMv += analogReadMilliVolts(BAT_VOLT_PIN);
  }
  float batVolts = (2.0 * totalMv / 16.0) / 1000.0;
  return batVolts * CALIBRATION_FACTOR;
}

String buildJson() {
  String json = "{";
  json += "\"freq\":" + String(get5GHzFrequencyMHz()) + ",";
  json += "\"channel\":" + String(WiFi.channel()) + ",";
  json += "\"clients\":" + String(WiFi.softAPgetStationNum()) + ",";
  json += "\"bat\":\"" + String(getBatteryVoltage(), 2) + " V\",";
  json += "\"uptime\":" + String(millis() / 1000) + ",";
  json += "\"fix\":" + String(hasGPSFix() ? "true" : "false") + ",";
  json += "\"lat\":\"" + getLatitude() + "\",";
  json += "\"lon\":\"" + getLongitude() + "\",";
  json += "\"alt\":\"" + getAltitude() + "\",";
  json += "\"maxAlt\":\"" + getMaxAltitude() + "\",";
  json += "\"vspd\":\"" + getVerticalSpeed() + "\",";
  json += "\"gspd\":\"" + getGroundSpeed() + "\",";
  json += "\"sats\":\"" + getSatellites() + "\",";
  json += "\"grid\":\"" + getMaidenhead() + "\",";
  json += "\"utc\":\"" + getUTCTime() + "\"";
  json += "}";
  return json;
}

void handleData() {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.send(200, "application/json", buildJson());
}

void handleRoot() {
  String html = "<!DOCTYPE html><html><head><title>WIFI HAB Sonde</title>"
                "<meta name='viewport' content='width=device-width, initial-scale=1'>"
                "<style>"
                "body{font-family:system-ui,sans-serif;margin:1.5rem;background:#f4f6f8;color:#222;}"
                "h1{margin-bottom:1rem;font-size:1.5rem;}"
                ".card{background:#fff;border:1px solid #d0d7de;border-radius:8px;padding:1rem 1.25rem;max-width:440px;margin-bottom:1rem;box-shadow:0 1px 3px rgba(0,0,0,0.05);}"
                ".card h3{margin-top:0;border-bottom:1px solid #eee;padding-bottom:0.4rem;font-size:1.1rem;}"
                ".row{display:flex;justify-content:space-between;padding:0.3rem 0;}"
                ".label{color:#555;}"
                ".val{font-weight:600;font-family:monospace;font-size:1rem;}"
                ".badge{padding:2px 8px;border-radius:12px;font-size:0.8rem;font-weight:600;}"
                ".fix-ok{background:#dafbe1;color:#1a7f37;}"
                ".fix-wait{background:#fff8c5;color:#9a6700;}"
                "</style></head><body>"
                "<h1>WIFI HAB Sonde (5 GHz AP)</h1>"

                "<div class='card'><h3>5 GHz Beacon &amp; Power</h3>"
                "<div class='row'><span class='label'>Frequency:</span><span class='val'><span id='freq'>" + String(get5GHzFrequencyMHz()) + "</span> MHz (Ch <span id='ch'>" + String(WiFi.channel()) + "</span>)</span></div>"
                "<div class='row'><span class='label'>Connected Clients:</span><span class='val' id='clients'>" + String(WiFi.softAPgetStationNum()) + "</span></div>"
                "<div class='row'><span class='label'>Battery:</span><span class='val' id='bat'>" + String(getBatteryVoltage(), 2) + " V</span></div>"
                "<div class='row'><span class='label'>Uptime:</span><span class='val'><span id='uptime'>" + String(millis() / 1000) + "</span> s</span></div>"
                "</div>"

                "<div class='card'><h3>Flight &amp; GPS Telemetry <span id='fixBadge' class='badge " + String(hasGPSFix() ? "fix-ok'>3D Fix" : "fix-wait'>Searching") + "</span></h3>"
                "<div class='row'><span class='label'>Altitude:</span><span class='val' id='alt'>" + getAltitude() + "</span></div>"
                "<div class='row'><span class='label'>Peak Altitude:</span><span class='val' id='maxAlt'>" + getMaxAltitude() + "</span></div>"
                "<div class='row'><span class='label'>Climb / Descent:</span><span class='val' id='vspd'>" + getVerticalSpeed() + "</span></div>"
                "<div class='row'><span class='label'>Ground Speed:</span><span class='val' id='gspd'>" + getGroundSpeed() + "</span></div>"
                "<div class='row'><span class='label'>Grid Locator:</span><span class='val' id='grid'>" + getMaidenhead() + "</span></div>"
                "<div class='row'><span class='label'>Latitude:</span><span class='val' id='lat'>" + getLatitude() + "</span></div>"
                "<div class='row'><span class='label'>Longitude:</span><span class='val' id='lon'>" + getLongitude() + "</span></div>"
                "<div class='row'><span class='label'>Satellites:</span><span class='val' id='sats'>" + getSatellites() + "</span></div>"
                "<div class='row'><span class='label'>GPS Time:</span><span class='val' id='utc'>" + getUTCTime() + "</span></div>"
                "</div>"

                "<script>"
                "function fetchTelemetry(){"
                "  var xhr = new XMLHttpRequest();"
                "  xhr.open('GET', '/data', true);"
                "  xhr.onreadystatechange = function(){"
                "    if(xhr.readyState === 4 && xhr.status === 200){"
                "      var d = JSON.parse(xhr.responseText);"
                "      document.getElementById('freq').textContent = d.freq;"
                "      document.getElementById('ch').textContent = d.channel;"
                "      document.getElementById('clients').textContent = d.clients;"
                "      document.getElementById('bat').textContent = d.bat;"
                "      document.getElementById('uptime').textContent = d.uptime;"
                "      document.getElementById('alt').textContent = d.alt;"
                "      document.getElementById('maxAlt').textContent = d.maxAlt;"
                "      document.getElementById('vspd').textContent = d.vspd;"
                "      document.getElementById('gspd').textContent = d.gspd;"
                "      document.getElementById('grid').textContent = d.grid;"
                "      document.getElementById('lat').textContent = d.lat;"
                "      document.getElementById('lon').textContent = d.lon;"
                "      document.getElementById('sats').textContent = d.sats;"
                "      document.getElementById('utc').textContent = d.utc;"
                "      var b = document.getElementById('fixBadge');"
                "      b.textContent = d.fix ? '3D Fix' : 'Searching';"
                "      b.className = d.fix ? 'badge fix-ok' : 'badge fix-wait';"
                "    }"
                "  };"
                "  xhr.send();"
                "}"
                "setInterval(fetchTelemetry, 2000);"
                "</script></body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("\n--- WIFI HAB Sonde (5 GHz AP Mode) Booting ---");

  // Enable XIAO ESP32-C5 onboard battery voltage monitor
  pinMode(BAT_VOLT_PIN, INPUT);
  pinMode(BAT_VOLT_PIN_EN, OUTPUT);
  digitalWrite(BAT_VOLT_PIN_EN, HIGH);

  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);

  // Strictly lock AP radio to 5 GHz band only
  WiFi.setBandMode(WIFI_BAND_MODE_5G_ONLY);

  // Configure static AP IP (192.168.4.1)
  WiFi.softAPConfig(apIP, gateway, subnet);

  // Start the 5 GHz Access Point on the selected channel
  bool apStarted;
  if (strlen(password) == 0) {
    apStarted = WiFi.softAP(ssid, NULL, wifiChannel); // Open 5 GHz AP
  } else {
    apStarted = WiFi.softAP(ssid, password, wifiChannel); // WPA2 5 GHz AP
  }

  if (apStarted) {
    Serial.println("5 GHz Access Point Started!");
    Serial.print("SSID: ");
    Serial.println(ssid);
    Serial.print("AP IP Address: http://");
    Serial.println(WiFi.softAPIP());
    Serial.print("Frequency: ");
    Serial.print(get5GHzFrequencyMHz());
    Serial.print(" MHz (Channel ");
    Serial.print(WiFi.channel());
    Serial.println(")");
  } else {
    Serial.println("Failed to start 5 GHz AP! Check that wifiChannel is a valid non-DFS 5 GHz channel.");
  }

  setupGPS();

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("WIFI HAB Sonde Webpage & /data API live at http://192.168.4.1 !");
}

void loop() {
  updateGPS();
  printGPSDebug();
  server.handleClient();
}
