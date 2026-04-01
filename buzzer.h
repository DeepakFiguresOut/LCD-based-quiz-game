/*  buzzer.h  –  Passive buzzer via LEDC PWM  */
#pragma once
#include <Arduino.h>
#include "config.h"

// ── Initialise LEDC channel ──────────────────────────────────
inline void buzzer_init() {
  ledcSetup(BUZZER_CH, 2000, 8);
  ledcAttachPin(BUZZER_PIN, BUZZER_CH);
  ledcWriteTone(BUZZER_CH, 0);
}

// ── Helper: play a single note for ms milliseconds ───────────
inline void _note(uint16_t freq, uint16_t ms) {
  if (freq == 0) {
    ledcWriteTone(BUZZER_CH, 0);
  } else {
    ledcWriteTone(BUZZER_CH, freq);
  }
  delay(ms);
}

// ── Welcome / startup jingle  (Super Mario Bros overworld intro, ~5 s) ──
inline void buzzer_welcome() {
  // Full opening phrase of Super Mario Bros overworld theme
  // Frequencies in Hz, durations in ms, 0 = rest
  static const uint16_t melody[] = {
    660, 660,   0, 660,   0, 510, 660,   0,
    770,   0,   0, 380,   0,   0,   0,
    510,   0,   0, 380,   0,   0, 320,   0,   0,
    440,   0, 480,   0,   0, 430,   0, 395,   0,   0,
    415, 450, 440, 0, 430, 0,
    660, 0, 660, 0, 660, 0,
    510, 660, 0, 770, 0, 0, 380
  };
  static const uint16_t durs[] = {
    100, 100,  50, 100,  50, 100, 100,  50,
    150,  50, 100, 100,  50, 100,  50,
    100,  50, 100, 100,  50, 100, 100,  50, 100,
    100,  50,  75,  75,  50, 100,  50, 100,  50, 100,
     75,  75,  75,  50,  75,  75,
    100, 100,  50, 100,  50, 100,
    100, 100,  50, 150,  50, 100, 150
  };
  const int N = sizeof(melody) / sizeof(melody[0]);

  bool ledState = false;
  uint32_t lastLedToggle = millis();
  const uint32_t LED_INTERVAL = 280;   // alternate LEDs every 280 ms

  for (int i = 0; i < N; i++) {
    // Toggle LEDs independently of note timing
    if (millis() - lastLedToggle >= LED_INTERVAL) {
      lastLedToggle = millis();
      ledState = !ledState;
      digitalWrite(LED_GREEN, ledState ? HIGH : LOW);
      digitalWrite(LED_RED,   ledState ? LOW  : HIGH);
    }

    if (melody[i] == 0) {
      ledcWriteTone(BUZZER_CH, 0);
    } else {
      ledcWriteTone(BUZZER_CH, melody[i]);
    }
    delay(durs[i]);
  }
  ledcWriteTone(BUZZER_CH, 0);
}

// ── Correct answer: cheerful ascending arpeggio ──────────────
inline void buzzer_correct() {
  int melody[] = {523, 659, 784, 1047};
  int dur[]    = {100, 100, 100, 200};
  for (int i = 0; i < 4; i++) _note(melody[i], dur[i]);
  ledcWriteTone(BUZZER_CH, 0);
}

// ── Wrong / timeout: low annoying buzz ───────────────────────
inline void buzzer_wrong() {
  _note(200, 400);
  _note(0,    80);
  _note(180, 400);
  ledcWriteTone(BUZZER_CH, 0);
}

// ── Final score fanfare ──────────────────────────────────────
inline void buzzer_gameover() {
  int melody[] = {784, 659, 523, 392, 330};
  int dur[]    = {150, 150, 150, 150, 400};
  for (int i = 0; i < 5; i++) _note(melody[i], dur[i]);
  ledcWriteTone(BUZZER_CH, 0);
}
