/*  ui.h  –  All screen rendering + input-handling logic  */
#pragma once
#include <TFT_eSPI.h>
#include "config.h"
#include "buttons.h"
#include "buzzer.h"
#include "leds.h"
#include "questions.h"

// ── Colour palette ────────────────────────────────────────────
#define C_BG       TFT_BLACK
#define C_ACCENT   0x07FF      // Cyan
#define C_CORRECT  0x07E0      // Green
#define C_WRONG    0xF800      // Red
#define C_GOLD     0xFFE0      // Yellow/Gold
#define C_WHITE    TFT_WHITE
#define C_DGREY    0x4208      // Dark grey
#define C_LGREY    0xBDF7      // Light grey
#define C_SELECTED 0x03BF      // Teal highlight

// ── Display constants ─────────────────────────────────────────
#define SCR_W  480
#define SCR_H  320

// ─────────────────────────────────────────────────────────────
//  Helper: centred text
// ─────────────────────────────────────────────────────────────
void screen_welcome();
void screen_category();
void screen_difficulty();
void screen_question();
void screen_result();

void handle_category_screen();
void handle_difficulty_screen();
void handle_question_screen();
void handle_result_screen();
static void draw_centred(const char* str, int y, uint8_t font, uint16_t color) {
  tft.setTextColor(color, C_BG);
  tft.setTextFont(font);
  int16_t tw = tft.textWidth(str);
  tft.setCursor((SCR_W - tw) / 2, y);
  tft.print(str);
}

// ─────────────────────────────────────────────────────────────
//  Helper: rounded filled rectangle (option box)
// ─────────────────────────────────────────────────────────────
static void draw_option_box(int x, int y, int w, int h,
                             uint16_t fill, uint16_t border,
                             const char* label, uint16_t textcol,
                             uint8_t font = 2) {
  tft.fillRoundRect(x, y, w, h, 6, fill);
  tft.drawRoundRect(x, y, w, h, 6, border);
  tft.setTextColor(textcol, fill);
  tft.setTextFont(font);
  int16_t tw = tft.textWidth(label);
  int16_t th = tft.fontHeight(font);
  tft.setCursor(x + (w - tw) / 2, y + (h - th) / 2);
  tft.print(label);
}

// ─────────────────────────────────────────────────────────────
//  Helper: status bar (top strip)
// ─────────────────────────────────────────────────────────────
static void draw_status_bar(uint8_t qNum, uint8_t total,
                              uint8_t score, uint8_t maxScore,
                              uint32_t timeLeft_ms) {
  tft.fillRect(0, 0, SCR_W, 28, C_DGREY);
  tft.setTextFont(2);

  // Question counter
  char buf[24];
  snprintf(buf, sizeof(buf), "Q %d/%d", qNum, total);
  tft.setTextColor(C_LGREY, C_DGREY);
  tft.setCursor(8, 6);
  tft.print(buf);

  // Score
  snprintf(buf, sizeof(buf), "Score: %d/%d", score, maxScore);
  int16_t tw = tft.textWidth(buf);
  tft.setCursor((SCR_W - tw) / 2, 6);
  tft.print(buf);

  // Timer bar (right side)
  uint16_t timerBarW = 80;
  uint16_t filled = (uint32_t)timerBarW * timeLeft_ms / QUESTION_TIMEOUT_MS;
  uint16_t col = (timeLeft_ms > 7000) ? C_CORRECT
               : (timeLeft_ms > 4000) ? C_GOLD
               : C_WRONG;
  tft.fillRect(SCR_W - timerBarW - 8, 8, timerBarW, 12, C_DGREY);
  tft.drawRect(SCR_W - timerBarW - 8, 8, timerBarW, 12, C_LGREY);
  tft.fillRect(SCR_W - timerBarW - 8, 8, filled, 12, col);

  snprintf(buf, sizeof(buf), "%ds", (timeLeft_ms + 999) / 1000);
  tft.setTextColor(C_WHITE, C_DGREY);
  tft.setCursor(SCR_W - 30, 6);
  tft.print(buf);
}

// ─────────────────────────────────────────────────────────────
//  SCREEN 1 – WELCOME
// ─────────────────────────────────────────────────────────────
void screen_welcome() {
  tft.fillScreen(C_BG);

  // ── Decorative border frame ─────────────────────────────────
  tft.fillRect(0,       0,   SCR_W, 5,     C_ACCENT);  // top
  tft.fillRect(0,       315, SCR_W, 5,     C_ACCENT);  // bottom
  tft.fillRect(0,       0,   5,     SCR_H, C_ACCENT);  // left
  tft.fillRect(SCR_W-5, 0,   5,     SCR_H, C_ACCENT);  // right

  // ── "Welcome to" – BIGGER (Font 4, Size 2) ──────────────────
  tft.setTextFont(4);
  tft.setTextSize(2); 
  tft.setTextColor(C_ACCENT, C_BG);
  const char* line1 = "Welcome to";
  int16_t tw1 = tft.textWidth(line1); 
  tft.setCursor((SCR_W - tw1) / 2, 20);
  tft.print(line1);

  // ── "QUIZ!" – (Font 4, Size 3) ──────────────────────────────
  tft.setTextSize(3); 
  tft.setTextColor(C_GOLD, C_BG);
  const char* line2 = "QUIZ!";
  int16_t tw2 = tft.textWidth(line2);
  tft.setCursor((SCR_W - tw2) / 2, 80);
  tft.print(line2);
  
  tft.setTextSize(1); // Reset scale for other text

  // ── Thin divider ────────────────────────────────────────────
  tft.drawFastHLine(30, 165, SCR_W - 60, C_DGREY);

  // ── Category teaser ─────────────────────────────────────────
    tft.setTextFont(2);
    tft.setTextColor(C_LGREY, C_BG);
    const char* cats = "CS  |  Geography  |  Geopolitics  |  Sports  |  GK";
    int16_t tw3 = tft.textWidth(cats);
    tft.setCursor((SCR_W - tw3) / 2, 175);
    tft.print(cats);

  // ── Coloured sparkle dots ───────────────────────────────────
  uint16_t dotColors[4] = {C_ACCENT, C_GOLD, C_CORRECT, C_WRONG};
  for (int i = 0; i < 28; i++) {
    tft.fillCircle(random(14, SCR_W - 14), random(195, 250), 2,
                   dotColors[random(0, 4)]);
  }

  // ── "Press any button" – PUSHED DOWN to Y=265 ───────────────
  const char* sub = ">> Press any button to start <<";
  tft.setTextFont(4);
  int16_t twSub = tft.textWidth(sub);
  int subX = (SCR_W - twSub) / 2;
  int subY = 265; 
  tft.setTextColor(C_WHITE, C_BG);
  tft.setCursor(subX, subY);
  tft.print(sub);

  // ── Play music ──────────────────────────────────────────────
  buzzer_welcome();
  leds_off();

  // ── Blink prompt and WAIT for button ────────────────────────
  bool promptVisible = true;
  uint32_t lastBlink = millis();

  while (true) {
    if (millis() - lastBlink >= 500) {
      lastBlink = millis();
      promptVisible = !promptVisible;
      tft.setTextFont(4);
      if (promptVisible) {
        tft.setTextColor(C_GOLD, C_BG);
        tft.setCursor(subX, subY);
        tft.print(sub);
      } else {
        // Clear text area
        tft.fillRect(subX - 2, subY - 2, twSub + 4, 30, C_BG);
      }
    }
    
    // Check buttons
    if (btn_up() || btn_down() || btn_select() || btn_back()) {
        break; 
    }
    delay(10);
  }

  leds_off();
  g_state.screen = SCREEN_CATEGORY;
  btn_flush();          // ← add this

  screen_category();
}


// ─────────────────────────────────────────────────────────────
//  SCREEN 2 – CATEGORY SELECTION
// ─────────────────────────────────────────────────────────────
static void _draw_category_list(int8_t cursor) {
  // Header
  tft.fillRect(0, 0, SCR_W, 40, C_ACCENT);
  tft.setTextFont(4);
  tft.setTextColor(C_BG, C_ACCENT);
  const char* hdr = "Select Category";
  int16_t tw = tft.textWidth(hdr);
  tft.setCursor((SCR_W - tw) / 2, 8);
  tft.print(hdr);

  // Items
  for (int i = 0; i < NUM_CATEGORIES; i++) {
    int y = 50 + i * 48;
    uint16_t fill   = (i == cursor) ? C_SELECTED : C_DGREY;
    uint16_t border = (i == cursor) ? C_ACCENT   : C_DGREY;
    uint16_t tcol   = (i == cursor) ? C_WHITE    : C_LGREY;

    tft.fillRoundRect(20, y, SCR_W - 40, 40, 6, fill);
    tft.drawRoundRect(20, y, SCR_W - 40, 40, 6, border);

    // Cursor arrow
    if (i == cursor) {
      tft.setTextColor(C_GOLD, fill);
      tft.setTextFont(2);
      tft.setCursor(28, y + 12);
      tft.print(">");
    }

    tft.setTextFont(4);
    tft.setTextColor(tcol, fill);
    int16_t tw2 = tft.textWidth(CATEGORY_NAMES[i]);
    tft.setCursor((SCR_W - tw2) / 2, y + 10);
    tft.print(CATEGORY_NAMES[i]);
  }

  // Footer hint
  tft.setTextFont(1);
  tft.setTextColor(C_DGREY, C_BG);
  tft.setCursor(4, 308);
  tft.print("SW1:Up  SW2:Dn  SW3:Sel");
}

void screen_category() {
  tft.fillScreen(C_BG);
  g_state.menuCursor = 0;
  g_state.menuMax    = NUM_CATEGORIES - 1;
  _draw_category_list(g_state.menuCursor);
}

void handle_category_screen() {
  bool changed = false;
  if (btn_up()) {
    if (g_state.menuCursor > 0) { g_state.menuCursor--; changed = true; }
  }
  if (btn_down()) {
    if (g_state.menuCursor < g_state.menuMax) { g_state.menuCursor++; changed = true; }
  }
  if (changed) _draw_category_list(g_state.menuCursor);

  if (btn_select()) {
    g_state.category = g_state.menuCursor;
    g_state.screen   = SCREEN_DIFFICULTY;
    btn_flush();        // ← add this

    screen_difficulty();
  }
}

// ─────────────────────────────────────────────────────────────
//  SCREEN 3 – DIFFICULTY SELECTION
// ─────────────────────────────────────────────────────────────
static void _draw_difficulty_list(int8_t cursor) {
  tft.fillRect(0, 0, SCR_W, 40, C_GOLD);
  tft.setTextFont(4);
  tft.setTextColor(C_BG, C_GOLD);
  const char* hdr = "Select Difficulty";
  int16_t tw = tft.textWidth(hdr);
  tft.setCursor((SCR_W - tw) / 2, 8);
  tft.print(hdr);

  // Show selected category
  tft.setTextFont(2);
  tft.setTextColor(C_LGREY, C_BG);
  char sub[40];
  snprintf(sub, sizeof(sub), "Category: %s", CATEGORY_NAMES[g_state.category]);
  tw = tft.textWidth(sub);
  tft.setCursor((SCR_W - tw) / 2, 46);
  tft.print(sub);

  static const uint16_t DIFF_COLORS[3] = {C_CORRECT, C_GOLD, C_WRONG};

  for (int i = 0; i < NUM_DIFFICULTIES; i++) {
    int y = 72 + i * 68;
    uint16_t fill   = (i == cursor) ? DIFF_COLORS[i] : C_DGREY;
    uint16_t border = (i == cursor) ? C_WHITE         : C_DGREY;
    uint16_t tcol   = (i == cursor) ? C_BG            : C_LGREY;

    tft.fillRoundRect(60, y, SCR_W - 120, 52, 8, fill);
    tft.drawRoundRect(60, y, SCR_W - 120, 52, 8, border);

    tft.setTextFont(4);
    tft.setTextColor(tcol, fill);
    int16_t tw2 = tft.textWidth(DIFFICULTY_NAMES[i]);
    tft.setCursor((SCR_W - tw2) / 2, y + 14);
    tft.print(DIFFICULTY_NAMES[i]);

    // Points hint
    char pts[16];
    snprintf(pts, sizeof(pts), "+%d pt/Q", DIFFICULTY_MULTIPLIER[i]);
    tft.setTextFont(2);
    tw2 = tft.textWidth(pts);
    tft.setTextColor((i == cursor) ? C_BG : C_DGREY, fill);
    tft.setCursor((SCR_W - tw2) / 2 + 80, y + 32);
    tft.print(pts);
  }

  tft.setTextFont(1);
  tft.setTextColor(C_DGREY, C_BG);
  tft.setCursor(4, 308);
  tft.print("SW1:Up  SW2:Dn  SW3:Sel  SW4:Back");
}

void screen_difficulty() {
  tft.fillScreen(C_BG);
  g_state.menuCursor = 0;
  g_state.menuMax    = NUM_DIFFICULTIES - 1;
  _draw_difficulty_list(g_state.menuCursor);
}

void handle_difficulty_screen() {
  bool changed = false;
  if (btn_up())   { if (g_state.menuCursor > 0)              { g_state.menuCursor--; changed = true; } }
  if (btn_down()) { if (g_state.menuCursor < g_state.menuMax) { g_state.menuCursor++; changed = true; } }
  if (changed) _draw_difficulty_list(g_state.menuCursor);

  if (btn_back()) {
    g_state.screen = SCREEN_CATEGORY;
    screen_category();
    return;
  }

  if (btn_select()) {
    g_state.difficulty = g_state.menuCursor;
    g_state.score      = 0;
    g_state.currentQ   = 0;
    shuffle_questions(g_state.questionOrder, QUESTIONS_PER_GAME);
    g_state.screen     = SCREEN_QUESTION;
    btn_flush();
    screen_question();
  }
}

// ─────────────────────────────────────────────────────────────
//  SCREEN 4 – QUESTION
// ─────────────────────────────────────────────────────────────
void screen_question() {
  tft.fillScreen(C_BG);

  uint8_t qi = g_state.questionOrder[g_state.currentQ];
  const Question* q = get_question(g_state.category, g_state.difficulty, qi);

  uint8_t maxScore = MAX_SCORE_PER_GAME[g_state.difficulty];
  draw_status_bar(g_state.currentQ + 1, QUESTIONS_PER_GAME,
                  g_state.score, maxScore, QUESTION_TIMEOUT_MS);

  // ── Question text box  y=30, h=90 ────────────────────────────
  tft.fillRoundRect(4, 30, SCR_W - 8, 90, 6, 0x1082);
  tft.drawRoundRect(4, 30, SCR_W - 8, 90, 6, C_ACCENT);

  // Measure question text — use font 4 if it fits in one line,
  // else drop to font 2 so word-wrap doesn't escape the box.
  tft.setTextFont(4);
  int qBoxW = SCR_W - 28;   // 10px pad each side + 4px border
  if (tft.textWidth(q->text) > qBoxW) {
    tft.setTextFont(2);     // smaller → wrap stays inside box
  }
  tft.setTextColor(C_WHITE, 0x1082);
  tft.setTextWrap(true);
  // Right-margin guard: TFT_eSPI wraps when cursor x >= SCR_W,
  // so we must set the viewport width. Use setViewport to clip.
  tft.setViewport(10, 36, SCR_W - 20, 84);   // x, y, w, h inside box
  tft.setCursor(0, 0);
  tft.print(q->text);
  tft.resetViewport();
  tft.setTextWrap(false);

  // ── 4 option buttons  2×2 grid ───────────────────────────────
  static const char* labels[4] = {"A", "B", "C", "D"};
  int bw     = (SCR_W - 16) / 2;  // 232px
  int bh     = 72;
  int startY = 128;
  int badgeR = 13;
  int badgeX = 18;                 // circle centre offset from box left
  int textX  = 38;                 // text start offset from box left
  int optW   = bw - textX - 6;    // available width for option text

  for (int i = 0; i < 4; i++) {
    int col = i % 2;
    int row = i / 2;
    int x   = 4      + col * (bw + 8);
    int y   = startY + row * (bh + 8);

    tft.fillRoundRect(x, y, bw, bh, 6, C_DGREY);
    tft.drawRoundRect(x, y, bw, bh, 6, C_ACCENT);

    // Letter badge
    tft.fillCircle(x + badgeX, y + bh / 2, badgeR, C_ACCENT);
    tft.setTextFont(2);
    tft.setTextColor(C_BG, C_ACCENT);
    tft.setCursor(x + badgeX - 5, y + bh / 2 - 8);
    tft.print(labels[i]);

    // ── Auto-size option text ─────────────────────────────────
    // Try font 4 first (~26px). If text width exceeds the
    // available space, fall back to font 2 (~16px).
    tft.setTextFont(4);
    bool useLarge = (tft.textWidth(q->opts[i]) <= optW);
    if (!useLarge) tft.setTextFont(2);

    uint8_t fontH = useLarge ? 26 : 16;
    tft.setTextColor(C_WHITE, C_DGREY);

    // Use viewport so any edge-case overflow is hard-clipped
    tft.setViewport(x + textX, y + bh / 2 - fontH / 2,
                    optW, fontH + 4);
    tft.setCursor(0, 0);
    tft.print(q->opts[i]);
    tft.resetViewport();
  }

  // Hint
  tft.setTextFont(1);
  tft.setTextColor(C_DGREY, C_BG);
  tft.setCursor(4, 308);
  tft.print("SW1:A  SW2:B  SW3:C  SW4:D");

  g_state.questionStart = millis();
  g_state.awaitingNext  = false;
}

// ─────────────────────────────────────────────────────────────
//  Highlight option on selection (correct = green, wrong = red)
// ─────────────────────────────────────────────────────────────
static void highlight_option(uint8_t idx, uint16_t color) {
  int bw = (SCR_W - 16) / 2;
  int bh = 72;                  // ← match new height
  int col = idx % 2;
  int row = idx / 2;
  int x = 4   + col * (bw + 8);
  int y = 128 + row * (bh + 8); // ← match new startY
  tft.drawRoundRect(x,   y,   bw,   bh, 6, color);
  tft.drawRoundRect(x+1, y+1, bw-2, bh-2, 5, color);
}

static void flash_answer(uint8_t chosen, uint8_t correct, bool isCorrect) {
  if (isCorrect) {
    highlight_option(chosen, C_CORRECT);
    led_correct_on();
    buzzer_correct();
  } else {
    highlight_option(chosen, C_WRONG);
    highlight_option(correct, C_CORRECT);  // also reveal correct
    led_wrong_on();
    buzzer_wrong();
  }
  // Overlay feedback text
  tft.fillRect(0, 270, SCR_W, 40, C_BG);
  tft.setTextFont(4);
  if (isCorrect) {
    tft.setTextColor(C_CORRECT, C_BG);
    draw_centred("Correct!", 274, 4, C_CORRECT);
  } else {
    tft.setTextColor(C_WRONG, C_BG);
    draw_centred("Wrong!", 274, 4, C_WRONG);
  }
  g_state.awaitingNext     = true;
  g_state.feedbackStart    = millis();
  g_state.lastAnswerCorrect = isCorrect;
}

// ─────────────────────────────────────────────────────────────
//  Timeout overlay
// ─────────────────────────────────────────────────────────────
static void show_timeout(uint8_t correct) {
  highlight_option(correct, C_CORRECT);
  led_wrong_on();
  buzzer_wrong();
  tft.fillRect(0, 270, SCR_W, 40, C_BG);
  draw_centred("Time's up!", 274, 4, C_WRONG);
  g_state.awaitingNext     = true;
  g_state.feedbackStart    = millis();
  g_state.lastAnswerCorrect = false;
}

void handle_question_screen() {
  if (g_state.awaitingNext) {
    // Update timer bar to 0 while waiting (cosmetic)
    if (millis() - g_state.feedbackStart >= ANSWER_FEEDBACK_MS) {
      leds_off();
      g_state.currentQ++;
      if (g_state.currentQ >= QUESTIONS_PER_GAME) {
        g_state.screen = SCREEN_RESULT;
        screen_result();
      } else {
        screen_question();
      }
    }
    return;
  }

  // ── Timer check ──────────────────────────────────────────
  uint32_t elapsed  = millis() - g_state.questionStart;
  uint32_t timeLeft = (elapsed >= QUESTION_TIMEOUT_MS) ? 0
                    : QUESTION_TIMEOUT_MS - elapsed;

  // Refresh timer bar every ~200 ms
  static uint32_t lastBarUpdate = 0;
  if (millis() - lastBarUpdate > 200) {
    lastBarUpdate = millis();
    uint8_t qi = g_state.questionOrder[g_state.currentQ];
    const Question* q = get_question(g_state.category, g_state.difficulty, qi);
    uint8_t maxScore = MAX_SCORE_PER_GAME[g_state.difficulty];
    draw_status_bar(g_state.currentQ + 1, QUESTIONS_PER_GAME,
                    g_state.score, maxScore, timeLeft);
  }

  if (timeLeft == 0) {
    uint8_t qi = g_state.questionOrder[g_state.currentQ];
    const Question* q = get_question(g_state.category, g_state.difficulty, qi);
    show_timeout(q->answer);
    return;
  }

  // ── Button → answer mapping ───────────────────────────────
  int8_t chosen = -1;
  if (btn_up())     chosen = 0;   // SW1 → A
  if (btn_down())   chosen = 1;   // SW2 → B
  if (btn_select()) chosen = 2;   // SW3 → C
  if (btn_back())   chosen = 3;   // SW4 → D

  if (chosen >= 0) {
    uint8_t qi = g_state.questionOrder[g_state.currentQ];
    const Question* q = get_question(g_state.category, g_state.difficulty, qi);
    bool correct = (chosen == q->answer);
    if (correct) {
      g_state.score += DIFFICULTY_MULTIPLIER[g_state.difficulty];
    }
    flash_answer(chosen, q->answer, correct);
  }
}

// ─────────────────────────────────────────────────────────────
//  SCREEN 5 – RESULT
// ─────────────────────────────────────────────────────────────
 void screen_result() {
  tft.fillScreen(C_BG);

  uint8_t maxScore = MAX_SCORE_PER_GAME[g_state.difficulty];
  uint8_t pct      = (uint16_t)g_state.score * 100 / maxScore;

  // Top bar
  tft.fillRect(0, 0, SCR_W, 40, C_GOLD);
  tft.setTextFont(4);
  tft.setTextColor(C_BG, C_GOLD);
  draw_centred("GAME OVER", 8, 4, C_BG);

  // Big score
  // char scoreBuf[24];
  // snprintf(scoreBuf, sizeof(scoreBuf), "%d / %d", g_state.score, maxScore);
  // tft.setTextFont(7);
  // uint16_t scColor = (pct >= 70) ? C_CORRECT : (pct >= 40) ? C_GOLD : C_WRONG;
  // draw_centred(scoreBuf, 55, 7, scColor);
    char scoreBuf[24];
    snprintf(scoreBuf, sizeof(scoreBuf), "%d / %d", g_state.score, maxScore);
    
    // Font 4 at size 3 is roughly the same height as Font 7 but has all characters
    tft.setTextFont(4);
    tft.setTextSize(3); 
    
    uint16_t scColor = (pct >= 70) ? C_CORRECT : (pct >= 40) ? C_GOLD : C_WRONG;
  
  // Calculate width manually for draw_centred because of the new text size
  int16_t scoreWidth = tft.textWidth(scoreBuf);
  tft.setTextColor(scColor, C_BG);
  tft.setCursor((SCR_W - scoreWidth) / 2, 55);
  tft.print(scoreBuf);
  
  tft.setTextSize(1);

  // Grade message
  const char* msg;
  if      (pct == 100) msg = "Perfect! Outstanding!";
  else if (pct >= 80)  msg = "Excellent work!";
  else if (pct >= 60)  msg = "Well done!";
  else if (pct >= 40)  msg = "Good effort!";
  else                 msg = "Keep practising!";
  draw_centred(msg, 148, 4, C_WHITE);

  // Category & difficulty summary
  char info[48];
  snprintf(info, sizeof(info), "%s  |  %s",
           CATEGORY_NAMES[g_state.category],
           DIFFICULTY_NAMES[g_state.difficulty]);
  tft.setTextFont(2);
  tft.setTextColor(C_LGREY, C_BG);
  int16_t tw = tft.textWidth(info);
  tft.setCursor((SCR_W - tw) / 2, 185);
  tft.print(info);

  // Progress bar
  int barW = SCR_W - 80;
  tft.fillRoundRect(40, 210, barW, 20, 4, C_DGREY);
  tft.fillRoundRect(40, 210, (uint16_t)barW * pct / 100, 20, 4, scColor);
  tft.drawRoundRect(40, 210, barW, 20, 4, C_LGREY);

  // Countdown hint
  tft.setTextFont(2);
  tft.setTextColor(C_DGREY, C_BG);
  tft.setCursor(4, 308);
  tft.print("Returning to menu in 10 s ... (Press any button to restart now)");

  buzzer_gameover();
  leds_off();

  // Flash LEDs based on result
  if (pct >= 60) {
    for (int i = 0; i < 4; i++) {
      digitalWrite(LED_GREEN, HIGH); delay(150);
      digitalWrite(LED_GREEN, LOW);  delay(100);
    }
  } else {
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_RED, HIGH); delay(200);
      digitalWrite(LED_RED, LOW);  delay(150);
    }
  }
  leds_off();

  g_state.feedbackStart = millis();   // reuse for countdown
}

void handle_result_screen() {
  // Any button → restart immediately
  if (btn_up() || btn_down() || btn_select() || btn_back()) {
    g_state.screen = SCREEN_CATEGORY;
    screen_category();
    return;
  }
  // Auto-restart after 10 s
  if (millis() - g_state.feedbackStart >= SCORE_DISPLAY_MS) {
    btn_flush();
    g_state.screen = SCREEN_WELCOME;
    screen_welcome();
  }
}
