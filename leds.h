/*  leds.h  –  Green & Red indicator LEDs  */
#pragma once
#include <Arduino.h>
#include "config.h"

inline void leds_init() {
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED,   OUTPUT);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED,   LOW);
}

inline void leds_off() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED,   LOW);
}

// Flash both LEDs alternately during welcome screen (2 s)
inline void leds_welcome() {
  for (int i = 0; i < 6; i++) {
    digitalWrite(LED_GREEN, i % 2 == 0 ? HIGH : LOW);
    digitalWrite(LED_RED,   i % 2 == 0 ? LOW  : HIGH);
    delay(300);
  }
  leds_off();
}

// Hold green for feedback duration (called once; non-blocking)
inline void led_correct_on()  { digitalWrite(LED_GREEN, HIGH); digitalWrite(LED_RED, LOW); }
inline void led_wrong_on()    { digitalWrite(LED_RED,  HIGH);  digitalWrite(LED_GREEN, LOW); }
