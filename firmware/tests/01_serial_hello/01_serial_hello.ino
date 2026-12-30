/*
 * Component Test 01: ESP32 Serial Hello World
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Purpose:
 *   Verifies basic ESP32 flashing and USB-to-Serial communication at 115200 baud.
 */

void setup() {
  Serial.begin(115200);               // Start serial communication at 115200 baud
  Serial.println("Hello, ESP32!");    // Print test greeting to Serial Monitor
}

void loop() {
  delay(10);                          // Short idle delay to keep watchdog happy
}
