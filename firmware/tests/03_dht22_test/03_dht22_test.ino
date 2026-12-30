/*
 * Component Test 03: DHT22 Temperature & Humidity Sensor Test (with OLED)
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Hardware Connections:
 *   - DHT22 DATA -> GPIO 19
 *   - DHT22 VCC  -> 3.3V
 *   - DHT22 GND  -> GND
 *   - OLED SDA   -> GPIO 21 (I2C 0x3C)
 *   - OLED SCL   -> GPIO 22 (I2C 0x3C)
 *
 * Required Libraries:
 *   - Wire (built-in)
 *   - Adafruit GFX Library
 *   - Adafruit SH110X
 *   - DHT sensor library (by Adafruit)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <DHT.h>

#define DHTPIN  19
#define DHTTYPE DHT22

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void displayString(String msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println(msg);
  display.display();
}

void processDHT() {
  // Read humidity and temperature values from the DHT22 sensor
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // --- Show Humidity ---
  if (isnan(h)) {
    displayString("DHT Error");
    Serial.println("DHT Error: Failed to read humidity");
  } else {
    String msg = "Humidity: " + String(h) + " %";
    displayString(msg);
    Serial.println(msg);
  }
  delay(2000);

  // --- Show Temperature ---
  if (isnan(t)) {
    displayString("DHT Error");
    Serial.println("DHT Error: Failed to read temperature");
  } else {
    String msg = "Temp: " + String(t) + " C";
    displayString(msg);
    Serial.println(msg);
  }
  delay(2000);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  display.begin(SCREEN_ADDRESS, true);
  displayString("DHT22 Test Ready");
  delay(1000);
}

void loop() {
  processDHT();
}
