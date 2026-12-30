/*
 * Component Test 05: Capacitive Soil Moisture Sensor Calibration Test
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Hardware Connections:
 *   - Soil Sensor SIG -> GPIO 36 (VP / ADC1_CH0)
 *   - Soil Sensor VCC -> 3.3V
 *   - Soil Sensor GND -> GND
 *
 * Purpose:
 *   Reads raw 12-bit ADC values (0-4095) from the capacitive soil moisture
 *   sensor and maps them to moisture percentage (0% dry to 100% wet).
 */

const int SOIL_PIN = 36;  // Analog input GPIO 36 (VP)

int getSoil(int raw) {
  // Higher ADC reading = drier soil (4000 -> 0%); lower reading = wetter (1500 -> 100%)
  int percent = map(raw, 4000, 1500, 0, 100);
  return constrain(percent, 0, 100);
}

void setup() {
  Serial.begin(115200);
  Serial.println("--- Soil Moisture Sensor Calibration ---");
}

void loop() {
  int rawValue = analogRead(SOIL_PIN);
  int moisturePercent = getSoil(rawValue);

  Serial.print("Raw Value: ");
  Serial.print(rawValue);
  Serial.print(" | Moisture: ");
  Serial.print(moisturePercent);
  Serial.println("%");

  delay(500);  // Sample every 0.5 seconds
}
