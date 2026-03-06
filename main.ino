// ================================================================
//  esp32-line-follower · main.ino
//  Hardware: ESP32S NodeMCU 38-pin
//            TB6612FNG dual motor driver
//            Robojunkies 8-channel IR sensor array
//            SSD1306 0.96" I2C OLED
// ================================================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "motors.h"
#include "ir_sensor.h"
#include "oled_display.h"
#include "config.h"

void setup() {
  Serial.begin(115200);
  Serial.println("[boot] esp32-line-follower starting...");

  motors_init();
  ir_init();
  oled_init();

  Serial.println("[boot] all systems ready");
  oled_splash();
  delay(1500);
}

void loop() {
  uint8_t sensors = ir_read();       // bitmask: bit7=S1 ... bit0=S8
  int error = ir_compute_error(sensors);

  int baseSpeed = BASE_SPEED;
  int correction = (int)(KP * error);

  int leftSpeed  = constrain(baseSpeed + correction, -MAX_SPEED, MAX_SPEED);
  int rightSpeed = constrain(baseSpeed - correction, -MAX_SPEED, MAX_SPEED);

  motors_set(leftSpeed, rightSpeed);
  oled_update(leftSpeed, rightSpeed, sensors, error);

  // All-white or all-dark = lost line → stop
  if (sensors == 0xFF || sensors == 0x00) {
    motors_stop();
    oled_status("LINE LOST");
  }
}
