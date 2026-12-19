#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "../Config.h"
#include "../TaskStorage/TaskStorage.h"
#include "DisplayUI.h"

extern Data taskData;

extern Adafruit_SSD1306 display;

extern bool isDisplayReady;

extern uint8_t taskCompletedCount;
extern uint8_t selectedTaskIndex;

uint8_t getScrollStartIndex() {
  int8_t startIndex = static_cast<int8_t>(selectedTaskIndex) - 1;
  int8_t maxStartIndex = static_cast<int8_t>(TASK_COUNT - VISIBLE_TASK_COUNT);

  if (startIndex < 0) {
    return 0;
  }

  if (startIndex > maxStartIndex) {
    return static_cast<uint8_t>(maxStartIndex);
  }

  return static_cast<uint8_t>(startIndex);
}

void renderDisplay() {
  if (!isDisplayReady) {
    return;
  }

  display.clearDisplay();

  renderHeader();
  renderTaskList(getScrollStartIndex());
  renderSummaryBar();

  display.display();
}

void renderHeader() {
  display.drawRect(0, 0, DISPLAY_WIDTH, TITLE_BAR_HEIGHT, SSD1306_WHITE);
  drawCenteredText(F("To-Do List"), 1, 0, 0, DISPLAY_WIDTH, TITLE_BAR_HEIGHT);
}

void renderTaskList(uint8_t scrollStartIndex) {
  const uint8_t contentHeight = DISPLAY_HEIGHT - TITLE_BAR_HEIGHT;
  const uint8_t taskAreaWidth = DISPLAY_WIDTH - SUMMARY_BAR_WIDTH;
  const uint8_t rowHighlightWidth = taskAreaWidth - (MARGIN * 2);

  display.drawRect(0, TITLE_BAR_HEIGHT, DISPLAY_WIDTH, contentHeight, SSD1306_WHITE);

  for (uint8_t i = 0; i < VISIBLE_TASK_COUNT; i++) {
    uint8_t taskIndex = scrollStartIndex + i;
    if (taskIndex >= TASK_COUNT) {
      break;
    }

    const Task& task = taskData.tasks[taskIndex];
    uint8_t rowTopY = TITLE_BAR_HEIGHT + MARGIN + (CHAR_HEIGHT * i * 2);

    char lineBuffer[TITLE_TEXT_LENGTH + 6];
    snprintf(lineBuffer, sizeof(lineBuffer), "%u. %s", taskIndex + 1, task.title);
    drawTextAt(lineBuffer, 1, MARGIN * 2, rowTopY);

    if (taskIndex == selectedTaskIndex) {
      display.drawRect(MARGIN, rowTopY - 1, rowHighlightWidth, CHAR_HEIGHT + 2, SSD1306_WHITE);
    }

    if (task.completed) {
      display.drawFastHLine(MARGIN, rowTopY + (CHAR_HEIGHT / 2), rowHighlightWidth, SSD1306_WHITE);
    }
  }
}

void renderSummaryBar() {
  const uint8_t barX = DISPLAY_WIDTH - SUMMARY_BAR_WIDTH - 1;
  const uint8_t barHeight = DISPLAY_HEIGHT - TITLE_BAR_HEIGHT;

  display.drawRect(barX, TITLE_BAR_HEIGHT, 2, barHeight, SSD1306_WHITE);

  char ratioBuffer[10];
  snprintf(ratioBuffer, sizeof(ratioBuffer), "%u/%u", taskCompletedCount, TASK_COUNT);
  drawCenteredText(ratioBuffer, 1, barX + 2, TITLE_BAR_HEIGHT, SUMMARY_BAR_WIDTH - 1, barHeight);
}

void drawCenteredText(const __FlashStringHelper* text, uint8_t textSize, uint8_t boxX, uint8_t boxY, uint8_t boxWidth, uint8_t boxHeight) {
  uint8_t textLength = strlen_P(reinterpret_cast<PGM_P>(text));
  uint8_t textPixelWidth = CHAR_WIDTH * textSize * textLength;
  uint8_t textPixelHeight = CHAR_HEIGHT * textSize;

  uint8_t cursorX = boxX + ((boxWidth > textPixelWidth) ? (boxWidth - textPixelWidth) / 2 : 0);
  uint8_t cursorY = boxY + ((boxHeight > textPixelHeight) ? (boxHeight - textPixelHeight) / 2 : 0);

  display.setTextSize(textSize);
  display.setCursor(cursorX, cursorY);
  display.print(text);
}

void drawCenteredText(const char* text, uint8_t textSize, uint8_t boxX, uint8_t boxY, uint8_t boxWidth, uint8_t boxHeight) {
  uint8_t textLength = strlen(text);
  uint8_t textPixelWidth = CHAR_WIDTH * textSize * textLength;
  uint8_t textPixelHeight = CHAR_HEIGHT * textSize;

  uint8_t cursorX = boxX + ((boxWidth > textPixelWidth) ? (boxWidth - textPixelWidth) / 2 : 0);
  uint8_t cursorY = boxY + ((boxHeight > textPixelHeight) ? (boxHeight - textPixelHeight) / 2 : 0);

  display.setTextSize(textSize);
  display.setCursor(cursorX, cursorY);
  display.print(text);
}

void drawTextAt(const char* text, uint8_t textSize, uint8_t x, uint8_t y) {
  display.setTextSize(textSize);
  display.setCursor(x, y);
  display.print(text);
}
