#pragma once
#include <Arduino.h>
#include "config.h"

// ── Pin definitions ──────────────────────────────────────────────
//  All on the RIGHT side of the ESP32S NodeMCU 38-pin board
//  S1 = leftmost sensor, S8 = rightmost sensor
#define IR_S1  15
#define IR_S2   2
#define IR_S3   4
#define IR_S4   5
#define IR_S5  18
#define IR_S6  19
#define IR_S7  23
#define IR_S8   0   // strapping pin — stays HIGH at boot, safe during run

#define IR_COUNT  8

// Sensor weights for error calculation (left=-7 to right=+7)
// Used to compute a single signed error from the bitmask
static const int IR_WEIGHTS[IR_COUNT] = { -7, -5, -3, -1, 1, 3, 5, 7 };

void    ir_init();
uint8_t ir_read();              // returns bitmask: 1 = line detected
int     ir_compute_error(uint8_t mask);  // returns weighted error
