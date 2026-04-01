/*
 * ============================================================
 *  ESP32 LCD Quiz Game
 *  Hardware:
 *    - ESP32 Dev Board
 *    - 3.5" TFT LCD (ILI9488, 8-bit parallel)
 *    - 4x Momentary Push Buttons (internal pull-up)
 *    - 1x Passive Buzzer (via BC547 transistor + 1k resistor)
 *    - Green LED (correct answer indicator)
 *    - Red   LED (wrong  answer indicator)
 *
 *  Pin map is in config.h
 * ============================================================
 */

#include <TFT_eSPI.h>          // TFT_eSPI library (configured via User_Setup.h)
#include "config.h"
#include "buzzer.h"
#include "leds.h"
#include "buttons.h"
#include "questions.h"
#include "ui.h"

// ── Global game state ────────────────────────────────────────
GameState g_state;

TFT_eSPI tft = TFT_eSPI();     // Single global display instance

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // Peripherals
  buzzer_init();
  leds_init();
  buttons_init();

  // Display
  tft.init();
  tft.setRotation(1);           // landscape
  tft.fillScreen(TFT_BLACK);

  // Seed RNG for question shuffling
  randomSeed(esp_random());

  // Boot splash → welcome screen
  screen_welcome();
}

// ─────────────────────────────────────────────────────────────
void loop() {
  switch (g_state.screen) {

    case SCREEN_WELCOME:
      // Welcome screen is self-contained; it transitions automatically
      // after the intro animation completes.  Nothing to poll here.
      break;

    case SCREEN_CATEGORY:
      handle_category_screen();
      break;

    case SCREEN_DIFFICULTY:
      handle_difficulty_screen();
      break;

    case SCREEN_QUESTION:
      handle_question_screen();
      break;

    case SCREEN_RESULT:
      handle_result_screen();
      break;
  }
}
