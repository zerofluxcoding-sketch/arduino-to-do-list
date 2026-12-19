#pragma once
#include <Arduino.h>

struct Task {
  char title[TITLE_TEXT_LENGTH];
  bool completed;

  void toggle() {
    completed = !completed;
  }
};

struct Data {
  uint8_t magicKey;
  Task tasks[TASK_COUNT];
};

uint8_t getScrollStartIndex();
void renderDisplay();
void renderHeader();
void renderTaskList(uint8_t scrollStartIndex);
void renderSummaryBar();
void drawCenteredText(const __FlashStringHelper* text, uint8_t textSize, uint8_t boxX, uint8_t boxY, uint8_t boxWidth, uint8_t boxHeight);
void drawCenteredText(const char* text, uint8_t textSize, uint8_t boxX, uint8_t boxY, uint8_t boxWidth, uint8_t boxHeight);
void drawTextAt(const char* text, uint8_t textSize, uint8_t x, uint8_t y);
