/*
 * Smart Home Automation using NodeMCU ESP8266 and Blynk IoT
 * 
 * Features:
 *   - Remote appliance control via Blynk mobile app
 *   - Auto light control based on LDR (room brightness)
 *   - Auto fan control based on DHT11 temperature
 *   - Real-time temperature & humidity monitoring
 *   - Estimated power consumption tracking
 *   - 1-hour manual override for lighting automation
 * 
 * Hardware:
 *   - NodeMCU ESP8266
 *   - 2-Channel Relay Module (Active LOW)
 *   - DHT11 Temperature & Humidity Sensor
 *   - LDR (Light Dependent Resistor) + 10kΩ resistor
 * 
 * Author: [Your Name]
 * Date:   2025
 */

// ─── Blynk Credentials ────────────────────────────────────────────────────────
#define BLYNK_TEMPLATE_ID   "YourTemplateID"
#define BLYNK_TEMPLATE_NAME "Home Automation"
#define BLYNK_AUTH_TOKEN    "YourAuthToken"

// ─── Libraries ────────────────────────────────────────────────────────────────
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

// ─── Wi-Fi Credentials ────────────────────────────────────────────────────────
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ─── Pin Definitions ──────────────────────────────────────────────────────────
#define RELAY1   D1   // Controls Light  (Active LOW)
#define RELAY2   D2   // Controls Fan    (Active LOW)
#define LDR_PIN  A0   // LDR analog input
#define DHTPIN   D5   // DHT11 data pin
#define DHTTYPE  DHT11

// ─── Blynk Virtual Pin Map ────────────────────────────────────────────────────
// V0 → Light Switch
// V1 → Fan Switch
// V2 → Light Level (%)
// V3 → Temperature (°C)
// V4 → Humidity (%)
// V5 → Auto Light Toggle
// V6 → Auto Fan Toggle
// V7 → Power Consumption (W)

// ─── Appliance Power Ratings ──────────────────────────────────────────────────
#define LIGHT_WATTAGE  30    // watts
#define FAN_WATTAGE    70    // watts

// ─── Automation Thresholds ────────────────────────────────────────────────────
#define LDR_LIGHT_ON_THRESHOLD   30   // % brightness — turn light ON below this
#define LDR_LIGHT_OFF_THRESHOLD  60   // % brightness — turn light OFF above this
#define TEMP_FAN_ON_THRESHOLD    32   // °C — turn fan ON above this

// ─── Override Duration ────────────────────────────────────────────────────────
const unsigned long OVERRIDE_DURATION = 3600000UL;  // 1 hour in milliseconds

// ─── Global State ─────────────────────────────────────────────────────────────
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

bool autoLight        = false;
bool autoFan          = false;
int  lightState       = 0;
int  fanState         = 0;
bool lightAutoState   = false;   // tracks current auto-triggered state
bool lightOverride    = false;   // true when manual override is active
unsigned long lightOverrideTime = 0;

// ─── Blynk Callbacks ──────────────────────────────────────────────────────────

// V0 — Light button in Blynk app
BLYNK_WRITE(V0) {
  lightState = param.asInt();

  if (autoLight && lightState == 0) {
    // User manually turned OFF while auto mode is ON → start override
    lightOverride     = true;
    lightOverrideTime = millis();
    digitalWrite(RELAY1, HIGH);   // OFF (Active LOW)
  } else if (autoLight && lightState == 1) {
    // User manually turned ON → cancel override
    lightOverride = false;
    digitalWrite(RELAY1, LOW);    // ON
  } else if (!autoLight) {
    // Pure manual control
    digitalWrite(RELAY1, !lightState);
  }
}

// V1 — Fan button in Blynk app
BLYNK_WRITE(V1) {
  fanState = param.asInt();
  if (!autoFan) {
    digitalWrite(RELAY2, !fanState);
  }
}

// V5 — Auto Light toggle
BLYNK_WRITE(V5) {
  autoLight = param.asInt();
}

// V6 — Auto Fan toggle
BLYNK_WRITE(V6) {
  autoFan = param.asInt();
}

// ─── Sensor Reading & Automation Logic (called every 2 seconds) ───────────────
void sendSensorData() {
  // --- Read Sensors ---
  int   ldrRaw      = analogRead(LDR_PIN);
  int   lightPercent = map(ldrRaw, 0, 1024, 0, 100);
  float temperature  = dht.readTemperature();
  float humidity     = dht.readHumidity();

  // Send sensor values to Blynk dashboard
  Blynk.virtualWrite(V2, lightPercent);
  Blynk.virtualWrite(V3, temperature);
  Blynk.virtualWrite(V4, humidity);

  // --- Manual Override Timer ---
  if (lightOverride) {
    if (millis() - lightOverrideTime >= OVERRIDE_DURATION) {
      lightOverride = false;  // Override expired — resume automation
    }
  }

  // --- Auto Light Logic (with hysteresis) ---
  if (autoLight && !lightOverride) {
    if (lightPercent < LDR_LIGHT_ON_THRESHOLD && !lightAutoState) {
      // Room is dark → turn light ON
      digitalWrite(RELAY1, LOW);
      lightState     = 1;
      lightAutoState = true;
      Blynk.virtualWrite(V0, 1);
    }
    if (lightPercent > LDR_LIGHT_OFF_THRESHOLD && lightAutoState) {
      // Room is bright → turn light OFF
      digitalWrite(RELAY1, HIGH);
      lightState     = 0;
      lightAutoState = false;
      Blynk.virtualWrite(V0, 0);
    }
  }

  // --- Auto Fan Logic ---
  if (autoFan) {
    if (temperature > TEMP_FAN_ON_THRESHOLD) {
      digitalWrite(RELAY2, LOW);   // ON
      fanState = 1;
      Blynk.virtualWrite(V1, 1);
    } else {
      digitalWrite(RELAY2, HIGH);  // OFF
      fanState = 0;
      Blynk.virtualWrite(V1, 0);
    }
  }

  // --- Power Consumption Estimate ---
  int power = 0;
  if (lightState) power += LIGHT_WATTAGE;
  if (fanState)   power += FAN_WATTAGE;
  Blynk.virtualWrite(V7, power);
}

// ─── Setup ────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // Initialize relay pins — HIGH = OFF (Active LOW relay)
  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  digitalWrite(RELAY1, HIGH);
  digitalWrite(RELAY2, HIGH);

  dht.begin();

  // Connect to Blynk cloud
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Schedule sensor reading every 2 seconds
  timer.setInterval(2000L, sendSensorData);
}

// ─── Main Loop ────────────────────────────────────────────────────────────────
void loop() {
  Blynk.run();
  timer.run();
}
