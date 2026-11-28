# 💓 IoT Health Monitoring System (ESP8266 & MAX30100)

A real-time embedded **IoT Health Monitoring System** built with an **ESP8266** microcontroller and a **MAX30100 Pulse Oximeter** sensor. The device hosts an asynchronous local web server that continuously tracks and displays **Heart Rate (BPM)** and **Blood Oxygen Saturation (SpO2 %)** with live AJAX auto-refresh.

---

### ⚙️ How It Works (Execution Flow)

1. **Wi-Fi & Web Server Initialization:**
   * Connects the ESP8266 to a local Wi-Fi network (`WiFi.begin`) and prints the assigned local IP address to the Serial Monitor (`115200` baud).
   * Starts an HTTP server (`ESP8266WebServer`) listening on port `80`.
2. **Biometric Sensor Acquisition:**
   * Initializes the **MAX30100** sensor over I2C (`Wire.h`) and configures the infrared LED current (`24mA`).
   * Samples pulse oximetry data every `3000 ms` (`REPORTING_PERIOD_MS`), logging BPM and SpO2 values to the Serial Monitor.
3. **Live AJAX Web Dashboard:**
   * Serves a responsive HTML/CSS interface displaying live Heart Rate and SpO2 cards with Font Awesome icons.
   * Uses embedded **AJAX (`XMLHttpRequest`)** to poll the ESP8266 server every `1000 ms`, updating vitals in the browser seamlessly without full-page reloads.

---

### 🔌 Hardware & Pinout (ESP8266 to MAX30100)

| **MAX30100 Pin** | **ESP8266 (NodeMCU) Pin** | **Function** |
|---|---|---|
| `VIN` | `3V3` | 3.3V Power Supply |
| `GND` | `GND` | Common Ground |
| `SDA` | `D2` (`GPIO 4`) | I2C Data Line |
| `SCL` | `D1` (`GPIO 5`) | I2C Clock Line |

---

### 🛠️ Tech Stack & Libraries

* **Microcontroller:** ESP8266 (NodeMCU / Wemos D1 Mini)
* **Sensor:** MAX30100 Pulse Oximeter & Heart-Rate Sensor
* **Firmware & Web:** C++ (Arduino IDE), `ESP8266WebServer`, `Wire.h`, `MAX30100_PulseOximeter.h`, HTML5, CSS3, AJAX

---

### 🚀 How to Run

1. Open `health_monitoring.ino` in the **Arduino IDE**.
2. Install the required board package and libraries:
   * **ESP8266 Board Manager** (`esp8266 by ESP8266 Community`)
   * **MAX30100lib** (by OXullo Intersecans) via Arduino Library Manager
3. Update the Wi-Fi credentials in the code:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
4. Wire the MAX30100 sensor to the ESP8266 using the pinout table above and upload the sketch.
5. Open the **Serial Monitor** at `115200` baud, copy the printed **IP address**, and open `http://<ESP8266-IP-ADDRESS>` in any browser connected to the same Wi-Fi network.
