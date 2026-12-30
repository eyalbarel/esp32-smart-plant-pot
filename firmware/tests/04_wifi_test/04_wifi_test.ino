/*
 * Component Test 04: ESP32 Wi-Fi Station Connection Test
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Purpose:
 *   Connects the ESP32 to a 2.4 GHz Wi-Fi access point in Station (STA) mode
 *   and prints the assigned local IP address to the Serial Monitor.
 *
 * Required Libraries:
 *   - WiFi (ESP32 Arduino Core - built-in)
 */

#include <WiFi.h>

// Replace with your Wi-Fi network credentials before uploading
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

void setupWiFi() {
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(ssid);

  // Configure ESP32 as a Wi-Fi Station (client)
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  setupWiFi();
}

void loop() {
  // Optional: add reconnect monitoring here if needed
  delay(1000);
}
