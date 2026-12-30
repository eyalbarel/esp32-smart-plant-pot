/*
 * Component Test 02: 0.96" OLED I2C Display Test
 * ============================================================================
 * Author: Eyal Barel
 * Board:  ESP32 Dev Module
 *
 * Hardware Connections:
 *   - OLED SDA -> GPIO 21
 *   - OLED SCL -> GPIO 22
 *   - OLED VCC -> 3.3V
 *   - OLED GND -> GND
 *
 * Required Libraries:
 *   - Wire (built-in)
 *   - SPI  (built-in)
 *   - Adafruit GFX Library
 *   - Adafruit SSD1306
 *
 * Note:
 *   This bench test uses Adafruit_SSD1306 as originally tested during bring-up.
 *   The main firmware uses Adafruit_SH110X for the SH1106 controller at the
 *   same I2C address (0x3C).
 */

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH   128   // OLED display width, in pixels
#define SCREEN_HEIGHT  64    // OLED display height, in pixels
#define OLED_RESET     -1    // Reset pin (-1 if sharing board reset)
#define SCREEN_ADDRESS 0x3C  // I2C address for 0.96" OLED display

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void displayText(const char* value) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println(value);
  display.display();
}

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;) {
      delay(100);  // Halt if OLED initialization fails
    }
  }

  display.clearDisplay();
  displayText("Hello world!");
  delay(2000);
}

void loop() {
  // Static display test - nothing to repeat in loop
}
