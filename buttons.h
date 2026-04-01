/*  buttons.h  –  Debounced push-button reading  */
#pragma once
#include <Arduino.h>
#include "config.h"

#define DEBOUNCE_MS 50

static const uint8_t BTN_PINS[4] = {BTN_UP, BTN_DOWN, BTN_SELECT, BTN_BACK};
static uint32_t _btn_last_time[4] = {0};
static bool     _btn_last_state[4] = {false};

inline void buttons_init() {
  for (int i = 0; i < 4; i++) {
    pinMode(BTN_PINS[i], INPUT_PULLUP);
  }
}
inline void btn_flush() {
  delay(200);
  // Drain any edges that fired during the delay
  for (int i = 0; i < 4; i++) {
    _btn_last_state[i] = (digitalRead(BTN_PINS[i]) == LOW);
  }
}

// Returns true on the falling edge (button just pressed), with debounce.
// idx: 0=UP, 1=DOWN, 2=SELECT, 3=BACK
inline bool btn_pressed(uint8_t idx) {
  bool raw = (digitalRead(BTN_PINS[idx]) == LOW);
  uint32_t now = millis();
  if (raw && !_btn_last_state[idx] && (now - _btn_last_time[idx] > DEBOUNCE_MS)) {
    _btn_last_state[idx] = true;
    _btn_last_time[idx]  = now;
    return true;
  }
  if (!raw) {
    _btn_last_state[idx] = false;
  }
  return false;
}

// Convenience wrappers
inline bool btn_up()     { return btn_pressed(0); }
inline bool btn_down()   { return btn_pressed(1); }
inline bool btn_select() { return btn_pressed(2); }
inline bool btn_back()   { return btn_pressed(3); }
