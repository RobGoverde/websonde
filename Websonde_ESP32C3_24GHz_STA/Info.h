/*
 * =========================================================================
 *  ESP32-C3 - Hardware & Pinout Summary (WIFI HAB Sonde - 2.4 GHz)
 * =========================================================================
 *
 *  1. GP-02 GPS Module (Serial1 @ 9600 baud):
 *     - GP-02 VCC  -->  3.3V (or 5V if breakout has an onboard regulator)
 *     - GP-02 GND  -->  GND
 *     - GP-02 TX   -->  GPIO 4 (ESP32-C3 RX)
 *     - GP-02 RX   -->  GPIO 5 (ESP32-C3 TX)
 *
 *  2. Battery Voltage Divider (ADC1_CH0 - 1:1 Ratio for 3.7V - 4.2V LiPo):
 *     - Battery +  -->  100 kOhm resistor  -->  GPIO 0
 *     - GPIO 0     -->  100 kOhm resistor  -->  GND
 *     - (Optional) 100 nF capacitor between GPIO 0 and GND for ADC stability
 *     - Battery -  -->  GND
 *
 *  3. Reserved Pins (Leave Disconnected):
 *     - GPIO 20 & GPIO 21: Hardware USB-UART Serial Monitor
 *     - GPIO 2, GPIO 8, GPIO 9: Boot strapping pins
 *
 *  4. Important Hardware & Arduino IDE Settings:
 *     - Board Selection: ESP32C3 Dev Module
 *     - USB CDC On Boot: Disabled (for boards with external CH340/CP2102 USB chip)
 *                        Enabled  (for boards with direct native USB like SuperMini)
 *     - Wi-Fi Band: 2.4 GHz only (Standard 20 MHz channels 1-13)
 * =========================================================================
 */
