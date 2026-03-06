#pragma once
#include <Arduino.h>
#include "config.h"

// OLED uses ESP32 default I2C: SDA = GPIO 21, SCL = GPIO 22
// No Wire.begin() pin args needed — Wire uses these by default

void oled_init();
void oled_splash();
void oled_update(int leftSpd, int rightSpd, uint8_t sensorMask, int error);
void oled_status(const char* msg);
