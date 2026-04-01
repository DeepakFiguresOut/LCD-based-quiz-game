/*  config.h  –  Pin assignments & shared data types  */
#pragma once

// ── Display (ILI9488 8-bit parallel via TFT_eSPI) ────────────
// These must ALSO match your User_Setup.h inside TFT_eSPI lib.
// Kept here as documentation; actual driver config lives in
// User_Setup.h (see User_Setup.h file in this project).

// ── Buzzer ───────────────────────────────────────────────────
// GPIO 25 is occupied by LCD_D3 on the parallel bus.
// GPIO 0 is the next available output-capable GPIO on a standard
// 38-pin ESP32 dev board that is NOT used by this project's wiring.
// It has an internal pull-up and drives LEDC PWM fine in normal operation.
#define BUZZER_PIN    0          // GPIO 0 → 1kΩ resistor → BC547 base
#define BUZZER_CH     0          // LEDC channel

// ── LEDs ─────────────────────────────────────────────────────
#define LED_GREEN     2
#define LED_RED      23

// ── Push Buttons (INPUT_PULLUP, active-LOW) ──────────────────
#define BTN_UP       18          // Switch 1 – navigate up   / option A
#define BTN_DOWN     19          // Switch 2 – navigate down / option B
#define BTN_SELECT   21          // Switch 3 – confirm        / option C
#define BTN_BACK     22          // Switch 4 – back / cancel  / option D

// ── Timing ───────────────────────────────────────────────────
#define WELCOME_ANIM_MS   2000   // Duration of welcome animation
#define ANSWER_FEEDBACK_MS 1200  // Show right/wrong before next question
#define SCORE_DISPLAY_MS  10000  // Show final score for 10 s then restart
#define QUESTION_TIMEOUT_MS 15000 // 15 sec per question

// ── Game configuration ───────────────────────────────────────
#define QUESTIONS_PER_GAME  10
#define QUESTIONS_IN_BANK   50
#define NUM_CATEGORIES       5
#define NUM_DIFFICULTIES     3

// ── Screen IDs ───────────────────────────────────────────────
enum Screen {
  SCREEN_WELCOME,
  SCREEN_CATEGORY,
  SCREEN_DIFFICULTY,
  SCREEN_QUESTION,
  SCREEN_RESULT
};

// ── Difficulty multipliers (score per correct answer) ────────
//    Easy → 1 pt, Medium → 2 pt, Hard → 3 pt
static const uint8_t DIFFICULTY_MULTIPLIER[3] = {1, 2, 3};
static const uint8_t MAX_SCORE_PER_GAME[3]    = {10, 20, 30};

// ── Global game state ─────────────────────────────────────────
struct GameState {
  Screen  screen         = SCREEN_WELCOME;
  uint8_t category       = 0;    // 0-4
  uint8_t difficulty     = 0;    // 0=Easy 1=Medium 2=Hard
  uint8_t currentQ       = 0;    // index into shuffled question list
  uint8_t score          = 0;
  uint8_t questionOrder[QUESTIONS_IN_BANK]; // shuffled indices
  int8_t  menuCursor     = 0;    // for category/difficulty menus
  uint8_t menuMax        = 0;    // max cursor position for current menu
  uint32_t questionStart = 0;    // millis() when question was shown
  bool    awaitingNext   = false;// true while showing feedback
  uint32_t feedbackStart = 0;
  bool    lastAnswerCorrect = false;
};

extern GameState g_state;
extern TFT_eSPI  tft;
