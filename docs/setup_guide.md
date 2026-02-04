# Setup Guide

## 1. Software Installation

### Arduino IDE Setup
1.  Install the [Arduino IDE](https://www.arduino.cc/en/software).
2.  Go to **File > Preferences**.
3.  Add the following URL to the "Additional Board Manager URLs" field: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
4.  Go to **Tools > Board > Boards Manager**.
5.  Search for and install "Heltec ESP32 Dev-Boards".
6.  Go to **Tools > Manage Libraries**.
7.  Install the following libraries:
    *   RadioLib
    *   ArduinoJson
    *   TinyGPSPlus

## 2. Hardware Connections

Connect the Heltec V3 to the GPS Module as follows:

| Heltec V3 | GPS Module |
| :-------- | :--------- |
| 3.3V      | VCC        |
| GND       | GND        |
| GPIO17    | TX         |
| GPIO16    | RX         |
