/*
 * Component Test 07: Water Pump & NPN Transistor Switching Test
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Hardware Connections:
 *   - GPIO 13 -> Base resistor -> 2N3904 NPN Transistor Base
 *   - Transistor Collector -> Water Pump (-)
 *   - Transistor Emitter   -> GND
 *   - Water Pump (+)       -> 3.3V / 5V supply rail
 *
 * Purpose:
 *   Cycles the water pump ON for 3 seconds and OFF for 5 seconds to verify
 *   the transistor switching stage.
 */

const int PUMP_PIN = 13;  // Digital output driving transistor base

void setup() {
  Serial.begin(115200);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);  // Ensure pump starts OFF
  Serial.println("--- Water Pump Test Ready ---");
}

void loop() {
  // Turn pump ON (drive transistor base HIGH)
  Serial.println("Pump ON (3s)");
  digitalWrite(PUMP_PIN, HIGH);
  delay(3000);

  // Turn pump OFF (drive transistor base LOW)
  Serial.println("Pump OFF (5s)");
  digitalWrite(PUMP_PIN, LOW);
  delay(5000);
}
