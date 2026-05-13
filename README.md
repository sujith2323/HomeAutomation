# 🏠 Smart Home Automation — NodeMCU ESP8266 + Blynk IoT

A Wi-Fi based smart home automation system that lets you remotely control and automate household appliances via the **Blynk** mobile app, with real-time environmental monitoring.

---

## 📸 Overview

| Feature | Description |
|---------|-------------|
| 💡 Light Automation | Auto ON/OFF based on room brightness (LDR) |
| 🌀 Fan Automation | Auto ON/OFF based on temperature (DHT11) |
| 📱 Remote Control | Blynk mobile app (iOS & Android) |
| 🌡️ Monitoring | Real-time temperature, humidity & light level |
| ⚡ Power Tracking | Estimated power consumption (W) |
| 🔒 Override | 1-hour manual override for lighting |

---

## 📁 Project Structure

```
smart-home-automation/
├── src/
│   └── smart_home_automation.ino   ← Main Arduino sketch
├── circuit_diagram/
│   ├── circuit_diagram.svg         ← Full wiring diagram (open in browser)
│   └── README.md                   ← Pin connection tables
├── docs/
│   └── Smart_Home_Report.pdf       ← Project report
└── README.md                       ← This file
```

---

## 🛒 Hardware Requirements

| Component | Quantity |
|-----------|----------|
| NodeMCU ESP8266 | 1 |
| 2-Channel Relay Module (Active LOW) | 1 |
| DHT11 Temperature & Humidity Sensor | 1 |
| LDR (Light Dependent Resistor) | 1 |
| 10kΩ Resistor | 1 |
| Jumper Wires | As needed |
| USB Cable (Micro-USB) | 1 |
| 5V Power Supply | 1 |

---

## ⚙️ Software Requirements

- [Arduino IDE](https://www.arduino.cc/en/software) (v1.8+ or v2.x)
- [Blynk IoT App](https://blynk.io/) (iOS / Android)
- Blynk account at [blynk.cloud](https://blynk.cloud)

### Arduino Libraries

Install these via **Sketch → Include Library → Manage Libraries**:

| Library | Purpose |
|---------|---------|
| `ESP8266WiFi` | Wi-Fi connectivity (included with ESP8266 board package) |
| `BlynkSimpleEsp8266` | Blynk IoT platform integration |
| `DHT sensor library` by Adafruit | DHT11 temperature & humidity |

### ESP8266 Board Support

1. Open Arduino IDE → **File → Preferences**
2. Add to "Additional Boards Manager URLs":
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. Go to **Tools → Board → Boards Manager** → search `esp8266` → Install

---

## 🔌 Wiring

See [`circuit_diagram/circuit_diagram.svg`](circuit_diagram/circuit_diagram.svg) for the full diagram.

### Quick Reference

```
NodeMCU D1  →  Relay IN1  (Light)
NodeMCU D2  →  Relay IN2  (Fan)
NodeMCU D5  →  DHT11 DATA
NodeMCU A0  →  LDR middle point (voltage divider with 10kΩ to GND)
NodeMCU VIN →  Relay VCC
NodeMCU 3.3V → DHT11 VCC, LDR one end
NodeMCU GND →  All GND
```

> ⚠️ **Safety Warning:** AC appliance wiring involves 230V mains voltage. This should only be done by a qualified electrician. The relay electrically isolates the microcontroller from high voltage.

---

## 📱 Blynk Setup

### 1. Create a Template

Log in at [blynk.cloud](https://blynk.cloud) → **New Template** → Name: `Home Automation`

### 2. Create Datastreams (Virtual Pins)

| Name | Virtual Pin | Data Type | Range |
|------|-------------|-----------|-------|
| Light Switch | V0 | Integer | 0–1 |
| Fan Switch | V1 | Integer | 0–1 |
| Light Level | V2 | Integer | 0–100 |
| Temperature | V3 | Double | 0–50 |
| Humidity | V4 | Double | 0–100 |
| Auto Light | V5 | Integer | 0–1 |
| Auto Fan | V6 | Integer | 0–1 |
| Power | V7 | Integer | 0–200 |

### 3. Build the Dashboard

Add these widgets in the Blynk app:

- **Button** → V0 (Light on/off)
- **Button** → V1 (Fan on/off)
- **Gauge / Label** → V2 (Light Level %)
- **Gauge / Label** → V3 (Temperature °C)
- **Gauge / Label** → V4 (Humidity %)
- **Switch** → V5 (Auto Light)
- **Switch** → V6 (Auto Fan)
- **Label / Gauge** → V7 (Power W)

---

## 🚀 Getting Started

### 1. Clone the Repo

```bash
git clone https://github.com/YOUR_USERNAME/smart-home-automation.git
cd smart-home-automation
```

### 2. Configure Credentials

Open `src/smart_home_automation.ino` and update:

```cpp
#define BLYNK_TEMPLATE_ID   "YourTemplateID"    // From Blynk console
#define BLYNK_TEMPLATE_NAME "Home Automation"
#define BLYNK_AUTH_TOKEN    "YourAuthToken"     // From Blynk console

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";
```

### 3. Upload to NodeMCU

1. Open `src/smart_home_automation.ino` in Arduino IDE
2. Select **Board:** `NodeMCU 1.0 (ESP-12E Module)`
3. Select the correct **Port**
4. Click **Upload**

### 4. Monitor

Open **Serial Monitor** at `115200` baud to see connection status and debug output.

---

## 🧠 Automation Logic

### Auto Light (LDR-based)
```
LDR reading < 30%  →  Light ON   (room is dark)
LDR reading > 60%  →  Light OFF  (room is bright)

Hysteresis band (30%–60%) prevents rapid flickering.
```

### Auto Fan (Temperature-based)
```
Temperature > 32°C  →  Fan ON
Temperature ≤ 32°C  →  Fan OFF
```

### Manual Override
```
If Auto Light is ON and user manually turns OFF the light:
  → Override activates for 1 hour
  → Automation is paused (light stays OFF)
  → After 1 hour, automation resumes automatically
```

### Power Estimation
```
Light ON  → +30W
Fan ON    → +70W
Both ON   → 100W total
```

---

## 📊 Specifications

| Parameter | Value |
|-----------|-------|
| Microcontroller | ESP8266 (80 MHz, 32-bit) |
| Operating Voltage | 3.3V (5V via USB) |
| Wi-Fi Standard | IEEE 802.11 b/g/n |
| Flash Memory | 4 MB |
| DHT11 Temp Range | 0°C to 50°C |
| DHT11 Humidity Range | 20% to 90% |
| Relay Type | Active LOW, 2-channel |
| Sensor Read Interval | Every 2 seconds |

---

## 🔮 Future Enhancements

- [ ] Voice assistant integration (Google Home / Alexa)
- [ ] Real-time current sensing (ACS712) for accurate power measurement
- [ ] Smart scheduling via Blynk Automations
- [ ] PIR motion detection for presence-based control
- [ ] Push notifications for temperature alerts
- [ ] OLED display for local status readout
- [ ] Solar power integration
- [ ] AI-based adaptive automation

---

## 📄 License

This project is open-source under the [MIT License](LICENSE).

---

## 🙌 Acknowledgements

- [Blynk IoT Platform](https://blynk.io)
- [ESP8266 Community](https://github.com/esp8266/Arduino)
- [Adafruit DHT Library](https://github.com/adafruit/DHT-sensor-library)
