/*
 * ============================================================================
 * ESP32 Smart Plant Pot - Main Firmware
 * ============================================================================
 * Author:  Eyal Barel
 * Board:   ESP32 Dev Module
 *
 * Description:
 *   Autonomous IoT plant monitoring and irrigation controller built around
 *   the ESP32. Continuously measures soil moisture, ambient temperature,
 *   humidity, and light intensity (Lux), displays live readings on a 0.96"
 *   OLED screen, activates a DC water pump when soil moisture drops below
 *   the active threshold, and supports two-way control & alerts via Telegram.
 *
 * Setup:
 *   Copy "secrets.example.h" to "secrets.h" in this directory and fill in
 *   your Wi-Fi and Telegram Bot credentials before uploading.
 *
 * Required Libraries:
 *   - Wire                 (ESP32 Arduino Core - built-in)
 *   - WiFi                 (ESP32 Arduino Core - built-in)
 *   - WiFiClientSecure     (ESP32 Arduino Core - built-in)
 *   - Adafruit GFX Library (Adafruit_GFX.h)
 *   - Adafruit SH110X      (Adafruit_SH110X.h)
 *   - DHT sensor library   (DHT.h, by Adafruit)
 *   - UniversalTelegramBot (UniversalTelegramBot.h, by Brian Lough)
 *   - ArduinoJson          (ArduinoJson.h, by Benoit Blanchon)
 *
 * Hardware Pinout (Actual Assembled Board):
 *   - OLED Display (0.96" 128x64 SH1106, I2C 0x3C): SDA = GPIO 21, SCL = GPIO 22
 *   - DHT22 Temperature & Humidity Sensor:          DATA = GPIO 19
 *   - Capacitive Soil Moisture Sensor:              SIG  = GPIO 36 (VP / ADC1_CH0)
 *   - LDR Light Sensor (Voltage Divider):           SIG  = GPIO 34 (ADC1_CH6)
 *     (Hardware patch: rerouted from schematic GPIO 23, which has no ADC)
 *   - Water Pump Control (2N3904 NPN Transistor):   CTRL = GPIO 13
 * ============================================================================
 */

#include <Wire.h>                 // I2C communication for OLED display
#include <Adafruit_GFX.h>         // Core graphics library
#include <Adafruit_SH110X.h>      // SH1106 128x64 OLED display driver
#include <DHT.h>                  // DHT22 temperature & humidity sensor library
#include <WiFi.h>                 // ESP32 Wi-Fi connectivity
#include <WiFiClientSecure.h>     // TLS/SSL client required by Telegram API
#include <UniversalTelegramBot.h> // Two-way Telegram Bot client
#include <ArduinoJson.h>          // JSON parser used by UniversalTelegramBot

#include "secrets.h"              // Local Wi-Fi & Telegram credentials (not committed)

// ============================================================================
// 1. Network & Telegram Configuration
// ============================================================================

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// ============================================================================
// 2. System Settings & Hardware Pinout
// ============================================================================

int wateringThreshold = 75;                   // Active soil moisture threshold (%)
String currentModeName = "Demo-75";           // Active plant profile name
const int PUMP_TIME = 3;                      // Pump activation duration (seconds)
const unsigned long updateInterval = 3000;    // Sensor update interval (ms)
const unsigned long botCheckInterval = 1000;  // Telegram polling interval (ms)

// OLED Display (I2C: SDA = GPIO 21, SCL = GPIO 22)
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// DHT22 Sensor
#define DHTPIN  19
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Analog Sensors & Actuator Pins
const int LDR_PIN  = 34;  // Analog input (ADC1_CH6) for LDR voltage divider
const int SOIL_PIN = 36;  // Analog input (ADC1_CH0 / VP) for soil moisture sensor
const int PUMP_PIN = 13;  // Digital output driving 2N3904 NPN transistor base

// Soil Moisture Calibration (Capacitive Sensor: higher ADC = drier soil)
const int SOIL_DRY_ADC = 4000;  // 0% moisture reference
const int SOIL_WET_ADC = 1500;  // 100% moisture reference

unsigned long lastUpdate = 0;
unsigned long lastBotCheck = 0;

// ============================================================================
// 3. Display, Notifications & Pump Control
// ============================================================================

void displayStatus(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println(line1);
  display.setCursor(0, 30);
  display.println(line2);
  display.display();
}

void notify(String tMsg, String oMsg) {
  Serial.println(tMsg);
  displayStatus("MODE: " + currentModeName, oMsg);

  if (WiFi.status() == WL_CONNECTED) {
    bot.sendMessage(CHAT_ID, tMsg, "Markdown");
  }
}

void runPump() {
  String alertMsg = "⚠️ *ACTION:* Watering (" + currentModeName +
                    " - " + String(wateringThreshold) + "% Threshold Trigger)";
  notify(alertMsg, "PUMPING WATER...");

  digitalWrite(PUMP_PIN, HIGH);
  delay(PUMP_TIME * 1000);
  digitalWrite(PUMP_PIN, LOW);
}

// ============================================================================
// 4. Sensor Reading & Calibration
// ============================================================================

float getLux() {
  int raw = analogRead(LDR_PIN);
  if (raw >= 4095) raw = 4094;  // Prevent division by zero at upper rail

  float vOut = (raw * 3.3) / 4095.0;
  if (vOut >= 3.29) vOut = 3.28;
  if (vOut <= 0.01) return 0.0; // Prevent division by zero in complete darkness

  // Approximate illuminance (Lux) from LDR voltage divider
  return 500000.0 / (10000.0 * ((3.3 / vOut) - 1.0));
}

int getSoil() {
  int raw = analogRead(SOIL_PIN);
  // Capacitive sensor outputs higher voltage in dry soil and lower in wet soil
  int percent = map(raw, SOIL_DRY_ADC, SOIL_WET_ADC, 0, 100);
  return constrain(percent, 0, 100);
}

// ============================================================================
// 5. Two-Way Telegram Command Handling
// ============================================================================

void handleNewMessages(int numNewMessages) {
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);

    // Security check: only allow commands from the authorized owner chat ID
    if (chat_id != String(CHAT_ID)) {
      Serial.println("Ignored unauthorized command from chat ID: " + chat_id);
      bot.sendMessage(chat_id, "Unauthorized user.", "");
      continue;
    }

    String text = bot.messages[i].text;

    if (text == "/start") {
      String welcome = "Smart Plant Pot Ready.\n"
                       "/cactus - Cactus mode (15%)\n"
                       "/standard - Standard mode (30%)\n"
                       "/demo - Demo mode (75%)\n"
                       "/status - Immediate sensor update";
      bot.sendMessage(CHAT_ID, welcome, "");
    }
    else if (text == "/cactus") {
      wateringThreshold = 15;
      currentModeName = "Cactus";
      bot.sendMessage(CHAT_ID, "🌵 Mode: Cactus (15%)", "");
    }
    else if (text == "/standard") {
      wateringThreshold = 30;
      currentModeName = "Standard";
      bot.sendMessage(CHAT_ID, "🌿 Mode: Standard (30%)", "");
    }
    else if (text == "/demo") {
      wateringThreshold = 75;
      currentModeName = "Demo-75";
      bot.sendMessage(CHAT_ID, "🚀 Demo Mode Active (75%)", "");
    }
    else if (text == "/status") {
      lastUpdate = 0;  // Trigger an immediate sensor reading on next loop cycle
    }
  }
}

// ============================================================================
// 6. Core Monitoring & Irrigation Logic
// ============================================================================

void processSystem() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  float lux = getLux();
  int soil = getSoil();

  if (isnan(t) || isnan(h)) {
    Serial.println("Error: Failed to read from DHT22 sensor.");
    return;
  }

  // Format detailed status report for Telegram
  String tMsg = "📊 *STATUS (" + currentModeName + ")*\n";
  tMsg += "🌡️ Temp: " + String(t, 1) + "C\n";
  tMsg += "☀️ Light: " + String((int)lux) + " Lux\n";
  tMsg += "🪴 Soil: " + String(soil) + "% (Target: " + String(wateringThreshold) + "%)";

  // Format compact summary for 128x64 OLED display
  String oMsg = "T:" + String(t, 1) + " L:" + String((int)lux) +
                "\nSoil: " + String(soil) + "%";

  // Evaluate whether soil moisture has dropped below the active threshold
  bool needWater = (soil < wateringThreshold);
  String advice = needWater
                    ? "\n💧 *Status:* BELOW TARGET - Watering..."
                    : "\n✅ *Status:* OK";

  notify(tMsg + advice, oMsg);

  if (needWater) {
    runPump();
  }
}

// ============================================================================
// 7. Setup & Main Loop
// ============================================================================

void setup() {
  Serial.begin(115200);

  // Initialize pump pin and ensure pump is OFF at startup
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  // Initialize SH1106 OLED display
  display.begin(SCREEN_ADDRESS, true);
  displayStatus("SYSTEM READY", "MODE: " + currentModeName);

  // Initialize DHT22 sensor
  dht.begin();

  // Connect to Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  client.setInsecure();  // Skip root CA verification for Telegram API simplicity

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected! IP: " + WiFi.localIP().toString());

  notify(
    "✅ *System Online* (" + currentModeName + " - Threshold: " + String(wateringThreshold) + "%)",
    "TARGET: " + String(wateringThreshold) + "%"
  );
}

void loop() {
  // Poll Telegram for incoming user commands
  if (millis() - lastBotCheck > botCheckInterval) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    while (numNewMessages) {
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastBotCheck = millis();
  }

  // Periodically sample sensors, update OLED/Telegram, and irrigate if needed
  if (lastUpdate == 0 || millis() - lastUpdate > updateInterval) {
    processSystem();
    lastUpdate = millis();
  }
}
