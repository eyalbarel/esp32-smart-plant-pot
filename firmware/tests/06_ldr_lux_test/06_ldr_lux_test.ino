/*
 * Component Test 06: LDR Light Sensor (Lux Estimation) Test
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Hardware Connections:
 *   - LDR Voltage Divider Output -> GPIO 34 (ADC1_CH6)
 *   - LDR VCC                    -> 3.3V
 *   - Pull-down Resistor         -> GND
 *
 * Note:
 *   GPIO 34 is used on the assembled board (hardware-patched from GPIO 23,
 *   which does not support analog ADC input on the ESP32).
 */

const int LDR_PIN = 34;  // Analog input GPIO 34 (ADC1_CH6)

float calculateLux(int raw) {
  // Prevent division by zero at upper ADC rail
  if (raw >= 4095) raw = 4094;

  // Convert 12-bit ADC value (0-4095) to voltage (0-3.3V)
  float vOut = (raw * 3.3) / 4095.0;
  if (vOut >= 3.29) vOut = 3.28;
  if (vOut <= 0.01) return 0.0;

  // Estimate light intensity in Lux from LDR resistance ratio
  return 500000.0 / (10000.0 * ((3.3 / vOut) - 1.0));
}

void setup() {
  Serial.begin(115200);
  Serial.println("--- LDR (Light Sensor) Test ---");
}

void loop() {
  int raw = analogRead(LDR_PIN);
  float lux = calculateLux(raw);

  Serial.print("Raw Value: ");
  Serial.print(raw);
  Serial.print(" | Light Level: ");
  Serial.print(lux);
  Serial.println(" Lux");

  delay(500);  // Sample twice per second
}
