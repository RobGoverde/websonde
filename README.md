# WIFI HAB Sonde (Websonde)

ESP32-based High-Altitude Balloon (HAB) telemetry beacon hosting a live GPS & RF webpage over 2.4 GHz or 5 GHz Wi-Fi.

## Variants
* **Websonde_ESP32C3_24GHz_STA** – Connects to a 2.4 GHz Wi-Fi network / HAMNET node
* **Websonde_XIAOC5_5GHz_STA** – Connects to a 5 GHz Wi-Fi network / HAMNET node (with manual channel lock)
* **Websonde_XIAOC5_5GHz_AP** – Standalone 5 GHz Access Point beacon for direct ground-station / recovery connections

## Setup
1. Open the folder matching your hardware in Arduino IDE.
2. Copy `secrets.h.example` to `secrets.h` and fill in your Wi-Fi SSID, password, and channel.
3. See `info.h` in each folder for exact GP-02 GPS and battery divider pinouts.
4. Install the **TinyGPSPlus** library in Arduino IDE and upload.
