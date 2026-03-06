#pragma once
#include <Arduino.h>

// ── Pin definitions ──────────────────────────────────────────────
//  All on the LEFT side of the ESP32S NodeMCU 38-pin board
#define AIN1  25    // Motor A direction 1
#define AIN2  26    // Motor A direction 2
#define PWMA  27    // Motor A PWM speed
#define BIN1  14    // Motor B direction 1
#define BIN2  12    // Motor B direction 2  ← strapping pin, keep LOW at boot
#define PWMB  13    // Motor B PWM speed
#define STBY  33    // TB6612FNG standby (HIGH = active)

#define CH_A    0   // LEDC channel for Motor A
#define CH_B    1   // LEDC channel for Motor B
#define PWM_FREQ   5000
#define PWM_RES       8   // 8-bit → 0–255

void motors_init();
void motors_set(int leftSpd, int rightSpd);   // -255 to 255
void motors_stop();
void motors_enable(bool en);
