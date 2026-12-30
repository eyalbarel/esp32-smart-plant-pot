🌐 **Language:** English | [עברית (Hebrew)](README.he.md)

# ESP32 Smart Plant Pot

An autonomous IoT plant monitoring and automated irrigation system powered by an **ESP32** microcontroller on a custom dual-regulator PCB. The system continuously measures soil moisture, ambient temperature, relative humidity, and light intensity (Lux), renders live readings on a 0.96" OLED display, triggers a submersible DC water pump when moisture falls below a configurable threshold, and provides two-way remote monitoring and mode switching via a **Telegram Bot**.

Built by **Eyal Barel** as a 12th-Grade Electronics & Computers Engineering final project at **Ort Shapira Scientific-Technological High School, Kfar Saba** (2025–2026).

---

## Key Features

- **Autonomous Closed-Loop Irrigation:** Continuously samples a capacitive soil moisture sensor (`GPIO 36`) and automatically drives a 3–6V mini submersible water pump (`GPIO 13` via a `2N3904` NPN low-side transistor stage) for 3-second cycles whenever moisture drops below the active threshold.
- **Multi-Sensor Environmental Telemetry:** Reads ambient temperature and humidity via a **DHT22** (`GPIO 19`) and estimates ambient illuminance in **Lux** using an **LDR voltage divider** (`GPIO 34`).
- **Live Local OLED Display:** Shows active plant profile, temperature, light level, soil moisture percentage, and pump status in real time on a 0.96" 128×64 **SH1106** I2C OLED (`0x3C`).
- **Two-Way Telegram Bot Control & Alerts:** Sends formatted status updates and watering alerts over TLS (`WiFiClientSecure` + `UniversalTelegramBot`) and accepts remote commands (`/start`, `/cactus`, `/standard`, `/demo`, `/status`) restricted to the authorized owner `CHAT_ID`.
- **Custom Dual-Rail PCB:** Designed in EasyEDA and Proteus with independent regulated **5V (`LM7805`)** and **3.3V (`LD1117V33`)** power rails, reverse-polarity protection diodes, decoupling capacitors, power indicator LEDs, and screw terminal blocks.

---

## Project Gallery

<table>
  <tr>
    <td align="center">
      <img src="docs/images/prototype.jpg" width="320" alt="Complete ESP32 Smart Plant Pot Prototype" /><br />
      <sub><b>Full System Prototype</b> — Custom PCB on standoffs, ESP32-S, submersible pump & tubing, and potted mint plant</sub>
    </td>
    <td align="center">
      <img src="docs/images/pcb-assembled.jpg" width="320" alt="Assembled Custom PCB" /><br />
      <sub><b>Assembled Custom PCB</b> — ESP32-S, dual TO-220 voltage regulators, screw terminals, LEDs & sensor harness</sub>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="docs/images/pcb-power-stage.jpg" width="320" alt="Dual Voltage Regulation Power Stage" /><br />
      <sub><b>Power Stage Close-Up</b> — ESP32-S (CP2102), LD1117V33 3.3V LDO, smoothing capacitors, protection diode & indicator LED</sub>
    </td>
    <td align="center">
      <img src="docs/images/soil-sensor-pot.jpg" width="320" alt="Capacitive Soil Moisture Sensor in Potted Plant" /><br />
      <sub><b>Soil Moisture Probe</b> — Corrosion-resistant capacitive sensor installed in the plant pot</sub>
    </td>
  </tr>
</table>

---

## Build Log & Demo Videos (YouTube)

Development milestones recorded throughout the engineering process from initial design to full IoT integration:

| # | Date | Milestone | Video |
| :-: | :--- | :--- | :--- |
| 1 | 2025-11-03 | Project kickoff & initial architecture planning | [Watch on YouTube](https://youtu.be/dLcEMJmmYA4) |
| 2 | 2025-11-04 | Electrical schematic & circuit design — Part 1 | [Watch on YouTube](https://youtu.be/x0ae-cueLGM) |
| 3 | 2025-11-04 | Electrical schematic & circuit design — Part 2 | [Watch on YouTube](https://youtu.be/x4-6cw-1CT0) |
| 4 | 2026-01-07 | Custom PCB arrival, power stage & initial board assembly | [Watch on YouTube](https://youtu.be/j-JUJjuGhNs) |
| 5 | 2026-02-04 | Sensor integration & LDR light sensor bring-up | [Watch on YouTube](https://youtu.be/nFUxLYa_IlQ) |
| 6 | 2026-02-05 | Multi-sensor integration & calibration progress | [Watch on YouTube](https://youtu.be/2L8Wi-mHXS4) |
| 7 | 2026-04-13 | Full system integration with Wi-Fi connectivity & Telegram bot alerts | [Watch on YouTube](https://youtu.be/Yyk0_Oe1VQY) |

---

## Hardware Architecture & Pinout

### Electrical Schematic & PCB Files

Click the schematic preview below to open the full vector PDF:

[![Electrical Schematic Preview](hardware/schematic/schematic.png)](hardware/schematic/schematic.pdf)

- **Vector Schematic (PDF):** [`hardware/schematic/schematic.pdf`](hardware/schematic/schematic.pdf)
- **Proteus PCB Layout Project:** [`hardware/pcb/smart_plant_pot.pdsprj`](hardware/pcb/smart_plant_pot.pdsprj)

### Power Architecture (Dual Parallel Rails)

Powered from an external **9V DC** supply split into two independent regulated branches, each protected by a `1N4007` reverse-polarity diode, `100µF` input/output decoupling capacitors, and a `390Ω` + red LED rail indicator:

| Rail | Regulator | Output | Purpose |
| :--- | :--- | :---: | :--- |
| **Main MCU Rail** | `LM7805` (Linear) | `5.0V` | Powers the ESP32 DevKit (`VIN`) |
| **Peripheral / Sensor Rail** | `LD1117V33` (LDO) | `3.3V` | Clean, low-ripple supply for sensors, OLED display, and pump stage |

### ESP32 GPIO Pinout (Actual Assembled Board)

| Peripheral / Module | Signal | ESP32 Pin | Interface / Notes |
| :--- | :--- | :---: | :--- |
| **0.96" OLED Display (`SH1106`, 128×64)** | `SDA` | `GPIO 21` | I2C Data (`0x3C`) |
| **0.96" OLED Display (`SH1106`, 128×64)** | `SCL` | `GPIO 22` | I2C Clock (`0x3C`) |
| **DHT22 Temp & Humidity Sensor** | `DATA` | `GPIO 19` | Single-wire digital bus |
| **Capacitive Soil Moisture Sensor** | `SIG` | `GPIO 36` | Analog (`VP` / `ADC1_CH0`); Dry ≈ `4000`, Wet ≈ `1500` |
| **LDR Light Sensor (Voltage Divider)** | `SIG` | `GPIO 34` | Analog (`ADC1_CH6`); hardware-reworked from `GPIO 23` |
| **Water Pump (`2N3904` NPN Stage)** | `CTRL` | `GPIO 13` | Digital output driving transistor base via current-limiting resistor |

---

## Bill of Materials (BOM)

Downloadable BOM files: [`hardware/bom/bom.csv`](hardware/bom/bom.csv) | [`hardware/bom/bom.xlsx`](hardware/bom/bom.xlsx)

| # | Component | Qty | Unit Price (ILS) | Total (ILS) |
| :-: | :--- | :-: | --: | --: |
| 1 | ESP32 ESP32S DevKit Wi-Fi / Bluetooth Board (CP2102) | 1 | 39.00 | 39.00 |
| 2 | DHT22 Temperature & Humidity Sensor | 1 | 18.00 | 18.00 |
| 3 | Capacitive Soil Moisture Sensor | 1 | 28.00 | 28.00 |
| 4 | LDR Light Dependent Resistor | 1 | 1.40 | 1.40 |
| 5 | 0.96" 128×64 I2C OLED Display Module | 1 | 29.00 | 29.00 |
| 6 | Mini Submersible Water Pump (3–6V, vertical) | 1 | 18.00 | 18.00 |
| 7 | 2-Pin Screw Terminal Block (`Tblock-M2`) | 4 | 0.80 | 3.20 |
| 8 | Protection Diode (`1N4007`) | 2 | Lab stock | 0.00 |
| 9 | 390Ω Resistor (LED current limiting) | 2 | Lab stock | 0.00 |
| 10 | 100µF Electrolytic Capacitor | 4 | Lab stock | 0.00 |
| 11 | Red Indicator LED | 2 | 0.18 | 0.36 |
| 12 | 1kΩ / 220Ω Resistors (BOM lists 1kΩ ×2; schematic uses 220Ω for `R-T` / `R-LDR`) | 2 | Lab stock | 0.00 |
| 13 | `LD1117V33` 3.3V LDO Voltage Regulator | 1 | Lab stock | 0.00 |
| 14 | `LM7805` 5V Linear Voltage Regulator | 1 | Lab stock | 0.00 |
| 15 | 10µF Capacitor (`C-EN`) | 1 | Lab stock | 0.00 |
| 16 | `2N3904` NPN Transistor (pump low-side driver) | 1 | Lab stock | 0.00 |
| | **Total** | **26** | | **136.96 ILS** |

---

## Engineering Challenges & Hardware Fixes

Real hardware bring-up surfaced several practical electrical and PCB layout issues that were diagnosed with a multimeter and resolved directly on the board:

1. **Dual-Rail Power Supply Rework (Reversed Regulator & Lifted Pad):**
   During initial PCB soldering, one voltage regulator was mounted backwards, causing reverse biasing across the rails (making the opposite rail's indicator LED glow faintly), burning an LED, and lifting a copper pad during desoldering. The regulator was re-oriented properly, the damaged LED was replaced, and manual jumper wires were routed to restore solid electrical continuity.
2. **DHT22 3-Pin Module on a 4-Pin PCB Footprint:**
   The PCB footprint was designed for a bare 4-pin DHT22 sensor, whereas the assembled module carried 3 pins (`VCC`, `DATA`, `GND` with an integrated pull-up resistor). The unused footprint pins were adapted cleanly with solder bridges so the module sits securely on the board.
3. **LDR ADC Pin Rework (`GPIO 23` → `GPIO 34`):**
   The first schematic routed the LDR voltage divider to `GPIO 23`, which is a digital-only pin with no ADC peripheral on the ESP32. Rather than spinning a new PCB, the copper trace between `R LDR` and `GPIO 23` was carefully cut on the top layer and a blue bodge wire was soldered on the underside to reroute the analog signal to `GPIO 34` (`ADC1_CH6`, safe to use concurrently with Wi-Fi).
4. **Compact `2N3904` NPN Pump Driver Instead of a Mechanical Relay:**
   To avoid bulky mechanical relay modules and coil noise while protecting the ESP32's 3.3V GPIO (max ~12–40 mA), the 3–6V mini water pump (200–500 mA) is switched via a low-side `2N3904` NPN transistor on `GPIO 13` with a `220Ω` base resistor (`Ib = (3.3V - 0.7V) / 220Ω ≈ 11.8 mA`).

<table>
  <tr>
    <td align="center">
      <img src="docs/images/pcb-pump-driver.jpg" width="320" alt="Pump Driver Transistor Stage and Cut LDR Trace" /><br />
      <sub><b>Pump Driver & Trace Cut</b> — <code>2N3904</code> (<code>WPUMP T</code>), <code>R TRANSISTOR</code>, <code>R LDR</code>, and the severed copper trace next to <code>R LDR</code></sub>
    </td>
    <td align="center">
      <img src="docs/images/pcb-ldr-rework.jpg" width="320" alt="Underside Blue Bodge Wire Rerouting LDR to GPIO34" /><br />
      <sub><b>Underside LDR Bodge Wire</b> — Blue jumper wire rerouting the LDR voltage divider to ADC1-capable <code>GPIO 34</code></sub>
    </td>
  </tr>
</table>

---

## Firmware Architecture, Setup & Usage

### Repository Structure

```text
esp32-smart-plant-pot/
├── README.md                                  # English documentation (this file)
├── README.he.md                               # Hebrew documentation (תיעוד בעברית)
├── .gitignore                                 # Excludes secrets.h, build artifacts & heavy media
├── docs/
│   └── images/                                # Curated hardware & rework photos
├── hardware/
│   ├── bom/
│   │   ├── bom.csv                            # Bill of Materials (CSV)
│   │   └── bom.xlsx                           # Bill of Materials (Excel with formulas)
│   ├── pcb/
│   │   └── smart_plant_pot.pdsprj             # Proteus PCB project
│   └── schematic/
│       ├── schematic.pdf                      # Full vector electrical schematic
│       └── schematic.png                      # High-res schematic preview
└── firmware/
    ├── smart_plant_pot/
    │   ├── smart_plant_pot.ino                # Main ESP32 application firmware
    │   └── secrets.example.h                  # Credentials template (copy to secrets.h)
    └── tests/                                 # 7 standalone component bring-up sketches
        ├── 01_serial_hello/
        ├── 02_oled_test/
        ├── 03_dht22_test/
        ├── 04_wifi_test/
        ├── 05_soil_moisture_test/
        ├── 06_ldr_lux_test/
        └── 07_water_pump_test/
```

### Arduino IDE Setup & Required Libraries

1. Install the **ESP32 Arduino Core** (`esp32` by Espressif Systems) via Arduino IDE **Boards Manager** and select **ESP32 Dev Module** (`115200` baud).
2. Install the following libraries from the Arduino **Library Manager**:
   - **Adafruit GFX Library** (`Adafruit_GFX.h`)
   - **Adafruit SH110X** (`Adafruit_SH110X.h`) — *used by the main firmware (`Adafruit SSD1306` is also used in `02_oled_test`)*
   - **DHT sensor library** by Adafruit (`DHT.h`)
   - **UniversalTelegramBot** by Brian Lough (`UniversalTelegramBot.h`)
   - **ArduinoJson** by Benoit Blanchon (`ArduinoJson.h`)
   - *(Built-in ESP32 core libraries: `Wire`, `WiFi`, `WiFiClientSecure`)*

### Credentials Configuration (`secrets.h`)

The firmware keeps Wi-Fi and Telegram credentials out of source control via `.gitignore`:

1. Copy [`firmware/smart_plant_pot/secrets.example.h`](firmware/smart_plant_pot/secrets.example.h) to `firmware/smart_plant_pot/secrets.h`.
2. Fill in your local credentials:
   ```cpp
   #define WIFI_SSID     "YOUR_WIFI_SSID"
   #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

   #define BOT_TOKEN     "YOUR_TELEGRAM_BOT_TOKEN"
   #define CHAT_ID       "YOUR_TELEGRAM_CHAT_ID"
   ```
3. Open [`firmware/smart_plant_pot/smart_plant_pot.ino`](firmware/smart_plant_pot/smart_plant_pot.ino) in Arduino IDE and upload to the ESP32.

### Telegram Bot Commands

The ESP32 polls Telegram every `1000 ms` (`botCheckInterval`) and sends sensor updates every `3000 ms` (`updateInterval`). Every incoming message is verified against the configured owner `CHAT_ID` inside `handleNewMessages()`; messages from any other chat ID receive `"Unauthorized user."` and are ignored.

| Command | Active Profile | Moisture Threshold | Description |
| :--- | :--- | :---: | :--- |
| `/start` | — | — | Prints the welcome message and available bot commands |
| `/cactus` | `Cactus` | `15%` | Low-moisture profile suited for succulents and cacti |
| `/standard` | `Standard` | `30%` | Balanced profile for standard houseplants and herbs |
| `/demo` | `Demo-75` *(boot default)* | `75%` | High-threshold demonstration mode for live testing |
| `/status` | *(current)* | *(current)* | Forces an immediate sensor sampling cycle and Telegram report |

### Standalone Hardware Bring-Up Tests (`firmware/tests/`)

Each subsystem was validated independently before full integration:

| # | Sketch | Purpose |
| :-: | :--- | :--- |
| 1 | [`01_serial_hello.ino`](firmware/tests/01_serial_hello/01_serial_hello.ino) | Basic ESP32 UART bring-up (`115200` baud) |
| 2 | [`02_oled_test.ino`](firmware/tests/02_oled_test/02_oled_test.ino) | 0.96" I2C OLED display check (`0x3C`, `SDA=21`, `SCL=22`) |
| 3 | [`03_dht22_test.ino`](firmware/tests/03_dht22_test/03_dht22_test.ino) | DHT22 temperature/humidity readout (`GPIO 19`) + SH1106 OLED |
| 4 | [`04_wifi_test.ino`](firmware/tests/04_wifi_test/04_wifi_test.ino) | ESP32 Wi-Fi station (`WIFI_STA`) connectivity test |
| 5 | [`05_soil_moisture_test.ino`](firmware/tests/05_soil_moisture_test/05_soil_moisture_test.ino) | Capacitive soil moisture ADC calibration (`GPIO 36`, dry `4000` → wet `1500`) |
| 6 | [`06_ldr_lux_test.ino`](firmware/tests/06_ldr_lux_test/06_ldr_lux_test.ino) | LDR voltage divider & Lux estimation test (`GPIO 34`) |
| 7 | [`07_water_pump_test.ino`](firmware/tests/07_water_pump_test/07_water_pump_test.ino) | `2N3904` transistor pump switching cycle (`GPIO 13`, 3s ON / 5s OFF) |

---

## Credits & Academic Context

- **Author:** Eyal Barel
- **Institution:** Ort Shapira Scientific-Technological High School, Kfar Saba
- **Program:** 12th-Grade Final Project — Electronics & Computers Engineering
- **Academic Year:** 2025–2026 (תשפ"ו)
- **Project Mentors:** Amit Rosler & Itzik Mashiach
