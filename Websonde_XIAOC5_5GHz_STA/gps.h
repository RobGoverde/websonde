#ifndef GPS_H
#define GPS_H

#include <TinyGPSPlus.h>

// Pins for Serial1 on ESP32-C3 (Avoid GPIO 20/21 used by Serial Monitor)
#define GPS_RX_PIN 4  // Connect to GP-02 TX
#define GPS_TX_PIN 5  // Connect to GP-02 RX
#define GPS_BAUD   9600

TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

// HAB Flight Tracking Variables
double maxAltitudeMeters = 0.0;
double lastAltitudeMeters = 0.0;
unsigned long lastAltSampleMs = 0;
double verticalSpeedMps = 0.0;
bool hasInitialAlt = false;

void setupGPS() {
  gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  Serial.println("GPS Serial1 initialized on GPIO 4 (RX) / GPIO 5 (TX).");
}

void updateGPS() {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Update peak altitude and calculate vertical speed (m/s) every 2 seconds
  if (gps.altitude.isValid() && gps.location.isValid()) {
    double currentAlt = gps.altitude.meters();

    if (!hasInitialAlt) {
      maxAltitudeMeters = currentAlt;
      lastAltitudeMeters = currentAlt;
      lastAltSampleMs = millis();
      hasInitialAlt = true;
    } else {
      if (currentAlt > maxAltitudeMeters) {
        maxAltitudeMeters = currentAlt;
      }

      unsigned long now = millis();
      unsigned long dt = now - lastAltSampleMs;
      if (dt >= 2000) {
        verticalSpeedMps = (currentAlt - lastAltitudeMeters) / (dt / 1000.0);
        lastAltitudeMeters = currentAlt;
        lastAltSampleMs = now;
      }
    }
  }
}

bool hasGPSFix() {
  return gps.location.isValid();
}

String getLatitude() {
  return gps.location.isValid() ? String(gps.location.lat(), 6) : "Waiting for fix...";
}

String getLongitude() {
  return gps.location.isValid() ? String(gps.location.lng(), 6) : "Waiting for fix...";
}

String getAltitude() {
  return gps.altitude.isValid() ? String(gps.altitude.meters(), 1) + " m" : "Waiting for fix...";
}

String getMaxAltitude() {
  return hasInitialAlt ? String(maxAltitudeMeters, 1) + " m" : "Waiting for fix...";
}

String getVerticalSpeed() {
  if (!hasInitialAlt) return "Waiting for fix...";
  char buf[16];
  snprintf(buf, sizeof(buf), "%+.1f m/s", verticalSpeedMps); // Shows +5.2 m/s or -8.4 m/s
  return String(buf);
}

String getGroundSpeed() {
  if (!gps.speed.isValid()) return "Waiting for fix...";
  return String(gps.speed.kmph(), 1) + " km/h";
}

String getSatellites() {
  return gps.satellites.isValid() ? String(gps.satellites.value()) : "0";
}

String getUTCTime() {
  if (gps.date.isValid() && gps.time.isValid() && gps.date.year() > 2020) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d UTC",
             gps.date.year(), gps.date.month(), gps.date.day(),
             gps.time.hour(), gps.time.minute(), gps.time.second());
    return String(buf);
  }
  return "Waiting for GPS clock...";
}

String getMaidenhead() {
  if (!gps.location.isValid()) return "Waiting for fix...";

  double lon = gps.location.lng() + 180.0;
  double lat = gps.location.lat() + 90.0;

  char fieldLon = 'A' + (int)(lon / 20.0);
  char fieldLat = 'A' + (int)(lat / 10.0);

  double remLon = fmod(lon, 20.0);
  double remLat = fmod(lat, 10.0);
  char sqLon = '0' + (int)(remLon / 2.0);
  char sqLat = '0' + (int)(remLat / 1.0);

  double subRemLon = fmod(remLon, 2.0);
  double subRemLat = fmod(remLat, 1.0);
  char subLon = 'a' + (int)(subRemLon * 12.0);
  char subLat = 'a' + (int)(subRemLat * 24.0);

  char grid[7] = { fieldLon, fieldLat, sqLon, sqLat, subLon, subLat, '\0' };
  return String(grid);
}

unsigned long lastGpsDebugMs = 0;

void printGPSDebug() {
  if (millis() - lastGpsDebugMs >= 5000) {
    lastGpsDebugMs = millis();
    Serial.print("[GPS Check] Chars RX: ");
    Serial.print(gps.charsProcessed());
    Serial.print(" | Valid Sentences: ");
    Serial.print(gps.passedChecksum());
    Serial.print(" | Sats: ");
    Serial.println(getSatellites());

    if (gps.charsProcessed() < 10) {
      Serial.println("  -> WARNING: No serial data from GP-02! Check D7 (RX) <-> GP-02 TX wiring and power.");
    }
  }
}

#endif
