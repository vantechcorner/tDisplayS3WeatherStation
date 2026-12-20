#pragma once

#include <Arduino.h>

// Waveshare ESP32-S3-Touch-LCD-1.54
// ST7789 backlight on GPIO 46; LCD reset is a direct GPIO (handled by TFT_eSPI)
#define WS154_TFT_BL_PIN 46
#define WS154_BOOT_BTN 0
#define WS154_PLUS_BTN 4

inline void ws154InitBacklight(uint8_t brightness = 220) {
  pinMode(WS154_TFT_BL_PIN, OUTPUT);
  ledcSetup(0, 5000, 8);
  ledcAttachPin(WS154_TFT_BL_PIN, 0);
  ledcWrite(0, brightness);
}

inline void ws154SetBacklight(uint8_t brightness) {
  ledcWrite(0, brightness);
}

inline void ws154InitBoard() {
  pinMode(WS154_BOOT_BTN, INPUT_PULLUP);
  pinMode(WS154_PLUS_BTN, INPUT_PULLUP);
  ws154InitBacklight();
}
