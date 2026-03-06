# esp32-line-follower

A clean, modular line-following robot built on the **ESP32S NodeMCU 38-pin** with proportional correction, a live OLED dashboard, and a Robojunkies 8-channel IR sensor array.

```
┌─────────────────────────────────────────────┐
│  ESP32S NodeMCU 38-pin                      │
│  ├── LEFT side  → TB6612FNG motor driver    │
│  └── RIGHT side → 8ch IR array + OLED I2C  │
└─────────────────────────────────────────────┘
```

---

## Hardware

| Component | Part |
|---|---|
| Microcontroller | ESP32S NodeMCU 38-pin |
| Motor driver | TB6612FNG dual H-bridge |
| IR sensor array | Robojunkies 8-channel |
| Display | SSD1306 0.96" 128×64 I2C OLED |
| Motors | 2× DC gear motors (4.5–13.5V) |

---

## Wiring

Pins are split cleanly across both sides of the ESP32 board — left for drive, right for sensors and display.

### TB6612FNG Motor Driver (left side)

| ESP32 GPIO | TB6612FNG | Function |
|---|---|---|
| GPIO 25 | AIN1 | Motor A direction 1 |
| GPIO 26 | AIN2 | Motor A direction 2 |
| GPIO 27 | PWMA | Motor A speed (PWM) |
| GPIO 14 | BIN1 | Motor B direction 1 |
| GPIO 12 | BIN2 | Motor B direction 2 |
| GPIO 13 | PWMB | Motor B speed (PWM) |
| GPIO 33 | STBY | Driver enable |
| 3.3V | VCC | Logic supply |
| VIN (5V) | VM | Motor supply |
| GND | GND | Common ground |

### 8-Channel IR Array (right side)

| IR Pin | ESP32 GPIO |
|---|---|
| S1 (leftmost) | GPIO 15 |
| S2 | GPIO 2 |
| S3 | GPIO 4 |
| S4 | GPIO 5 |
| S5 | GPIO 18 |
| S6 | GPIO 19 |
| S7 | GPIO 23 |
| S8 (rightmost) | GPIO 0 |
| VCC | VIN (5V) |
| GND | GND |

### SSD1306 OLED (right side, I2C)

| OLED Pin | ESP32 GPIO |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | VIN (5V) |
| GND | GND |

> GPIO 21 and 22 are the ESP32's hardware I2C pins. `Wire.h` uses them by default — no extra configuration needed.

---

## Pin Notes

| GPIO | Note |
|---|---|
| GPIO 12 | Strapping pin — keep LOW at boot. Fine during normal operation. |
| GPIO 0 | Strapping pin — must be HIGH at boot or ESP32 enters flash mode. |
| GPIO 2 | Onboard LED — blinks with S2 IR readings. |
| GPIO 15 | Silences boot log if pulled LOW — harmless in use. |
| GPIO 36/39/34/35 | Input-only pins — intentionally left unused. |

---

## Software

### Dependencies

Install via Arduino IDE **Library Manager**:

- `Adafruit SSD1306`
- `Adafruit GFX Library`

### Project Structure

```
src/
├── main.ino          ← entry point, main loop
├── config.h          ← all tunable parameters (start here)
├── motors.h/.cpp     ← TB6612FNG driver abstraction
├── ir_sensor.h/.cpp  ← IR array reading + error calculation
└── oled_display.h/.cpp ← SSD1306 display routines
```

### Configuration (`config.h`)

All tunable parameters live in one place:

```cpp
#define KP          25.0f   // proportional gain
#define BASE_SPEED  180     // straight-line cruise speed (0–255)
#define MAX_SPEED   255     // motor PWM ceiling
#define LINE_IS_DARK  1     // 1 = dark line on light surface (default)
#define OLED_ADDR  0x3C     // try 0x3D if screen stays blank
```

---

## How It Works

The 8 IR sensors are assigned weights from **−7** (far left) to **+7** (far right). Each loop:

1. Read bitmask from all 8 sensors
2. Compute weighted average error across active sensors
3. Apply proportional correction: `correction = KP × error`
4. Left motor gets `base + correction`, right motor gets `base − correction`
5. OLED updates with sensor bar, motor speeds, and error value

If all sensors read the same value (line lost), motors stop and the OLED shows `LINE LOST`.

---

## Tuning

| Symptom | Fix |
|---|---|
| Oscillates / wiggles | Decrease `KP` |
| Sluggish on curves | Increase `KP` |
| Drifts off straight sections | Small `KI` (enable integral term) |
| Overshoots sharp corners | Add `KD` (derivative term) |
| Too slow overall | Increase `BASE_SPEED` |

---

## OLED Display Layout

```
IR: [■][■][□][■][■][□][□][□]   ← live sensor bar
────────────────────────────
ERR: -3
L: FWD [████████░░░░░░░░░░░░]
R: FWD [██████████████░░░░░░]
────────────────────────────
L: 72%                  R: 88%
```

---

## License

MIT
