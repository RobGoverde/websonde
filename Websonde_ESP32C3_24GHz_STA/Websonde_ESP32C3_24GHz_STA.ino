#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"
#include "gps.h"

// Battery ADC Configuration (GPIO 0 with 1:1 voltage divider: 100k + 100k)
#define BAT_ADC_PIN 0
#define DIVIDER_RATIO 2.0        // Change if using different resistor ratios
#define CALIBRATION_FACTOR 1.00  // Fine-tune against your multimeter reading

WebServer server(80);

int getWiFiFrequencyMHz() {
  int channel = WiFi.channel();
  if (channel >= 1 && channel <= 13) {
    return 2407 + (channel * 5);
  } else if (channel == 14) {
    return 2484;
  }
  return 0;
}

float getBatteryVoltage() {
  // Average 16 factory-calibrated millivolt samples to reduce ADC noise
  uint32_t totalMv = 0;
  for (int i = 0; i < 16; i++) {
    totalMv += analogReadMilliVolts(BAT_ADC_PIN);
  }
  float pinVolts = (totalMv / 16.0) / 1000.0;
  return pinVolts * DIVIDER_RATIO * CALIBRATION_FACTOR;
}

String buildJson() {
  String json = "{";
  json += "\"freq\":" + String(getWiFiFrequencyMHz()) + ",";
  json += "\"channel\":" + String(WiFi.channel()) + ",";
  json += "\"rssi\":" + String(WiFi.RSSI()) + ",";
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
                "<h1>WIFI HAB Sonde</h1>"

                "<div class='card'><h3>RF &amp; Power</h3>"
                "<div class='row'><span class='label'>Frequency:</span><span class='val'><span id='freq'>" + String(getWiFiFrequencyMHz()) + "</span> MHz (Ch <span id='ch'>" + String(WiFi.channel()) + "</span>)</span></div>"
                "<div class='row'><span class='label'>Signal (RSSI):</span><span class='val'><span id='rssi'>" + String(WiFi.RSSI()) + "</span> dBm</span></div>"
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
                "      document.getElementById('rssi').textContent = d.rssi;"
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

  Serial.println("\n--- WIFI HAB Sonde Booting ---");

  // Configure ADC attenuation (11dB allows measuring up to ~2.5V–3.1V on GPIO 0)
  analogSetAttenuation(ADC_11db);

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(200);

  WiFi.setMinSecurity(WIFI_AUTH_WPA2_PSK);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  Serial.print("Connecting to: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    attempts++;
    if (attempts % 10 == 0) {
      Serial.print(" [Status: ");
      Serial.print(WiFi.status());
      Serial.println("]");
      WiFi.disconnect();
      delay(100);
      WiFi.begin(ssid, password);
    }
  }

  Serial.println("\nConnected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("Frequency: ");
  Serial.print(getWiFiFrequencyMHz());
  Serial.print(" MHz (Channel ");
  Serial.print(WiFi.channel());
  Serial.println(")");

  setupGPS();

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("WIFI HAB Sonde Webpage & /data API live!");
}

void loop() {
  updateGPS();
  server.handleClient();
}
