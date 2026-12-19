/*
 * =========================================================================
 *  Seeed Studio XIAO ESP32-C5 - Hardware & Pinout Summary (WIFI HAB Sonde)
 * =========================================================================
 *
 *  1. GP-02 GPS Module (Serial1 @ 9600 baud):
 *     - GP-02 VCC  -->  3V3 (or 5V if breakout has an onboard regulator)
 *     - GP-02 GND  -->  GND
 *     - GP-02 TX   -->  D7 (GPIO 24 / XIAO RX)
 *     - GP-02 RX   -->  D6 (GPIO 23 / XIAO TX)
 *
 *  2. Battery Power & Built-in Voltage Divider (No external resistors needed):
 *     - Battery +  -->  BAT+ solder pad on bottom of XIAO (3.7V - 4.2V 1S LiPo)
 *     - Battery -  -->  BAT- solder pad on bottom of XIAO
 *     - Internal ADC Sense Pin: GPIO 6 (1:2 divider ratio)
 *     - Internal ADC Enable Pin: GPIO 26 (driven HIGH in setup())
 *
 *  3. Important Hardware & Arduino IDE Settings:
 *     - External 5 GHz Antenna: MUST be connected to the U.FL connector before power-on!
 *     - Board Selection: XIAO_ESP32C5 (ESP32 Arduino Core 3.3.5+)
 *     - USB CDC On Boot: Enabled (required for Serial Monitor over native USB-C)
 *     - 5 GHz AP Channels: Use non-DFS channels (36, 40, 44, 48 or 149-165)
 * =========================================================================
 */
