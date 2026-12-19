#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "TaskStorage/TaskStorage.h"
#include "DisplayUI/DisplayUI.h"
#include "Sound/Sound.h"

Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, DISPLAY_RESET_PIN);

Data taskData;

bool isDisplayReady = false;
bool needsRedraw = false;
uint32_t lastInputCheckMs = 0;
uint8_t taskCompletedCount = 0;
uint8_t selectedTaskIndex = 0;

const uint8_t BUTTON_COUNT = 3;
const uint8_t BUTTON_PINS[BUTTON_COUNT] = { 6, 5, 4 };

// TODO: Place Button Struct into its own folder
struct Button {
  uint8_t pin;
  bool activeLow;
  bool allowRepeat;

  bool rawState = false;
  bool stableState = false;
  uint32_t lastChangeMs = 0;
  uint32_t pressedAtMs = 0;
  uint32_t lastRepeatMs = 0;

  Button(uint8_t p, bool activeLowMode = true, bool allowRepeatMode = false)
    : pin(p), activeLow(activeLowMode), allowRepeat(allowRepeatMode) {}
};

bool readRawPress(const Button& b) {
  bool value = digitalRead(b.pin);
  return b.activeLow ? value == LOW : value == HIGH;
}

bool buttonTriggered(Button& b, uint32_t nowMs) {
  bool raw = readRawPress(b);

  if (raw != b.rawState) {
    b.rawState = raw;
    b.lastChangeMs = nowMs;
  }

  if ((nowMs - b.lastChangeMs >= DEBOUNCE_MS) && (raw != b.stableState)) {
    b.stableState = raw;
    if (b.stableState) {
      b.pressedAtMs = nowMs;
      b.lastRepeatMs = nowMs;
      return true;
    }
  }

  if (b.allowRepeat && b.stableState) {
    if ((nowMs - b.pressedAtMs >= HOLD_DELAY_MS) && (nowMs - b.lastRepeatMs >= REPEAT_INTERVAL_MS)) {
      b.lastRepeatMs = nowMs;
      return true;
    }
  }

  return false;
}

Button btnUp = {BUTTON_PINS[0], true, true};
Button btnToggle = {BUTTON_PINS[1], true, false};
Button btnDown = {BUTTON_PINS[2], true, true};

void initButtons();
void initOled();
void updateTaskCompletedCount();

void setup() {
  Wire.begin();
  Wire.setWireTimeout(WIRE_TIMEOUT_MS, true);

  loadTaskDataFromEEPROM();
  updateTaskCompletedCount();

  pinMode(BUZZER_PIN, OUTPUT);
  initButtons();
  initOled();
}

void loop() {
  uint32_t nowMs = millis();

  if (buttonTriggered(btnUp, nowMs)) {
    playInteractionSound();
    if (selectedTaskIndex > 0) {
      selectedTaskIndex--;
    }
    needsRedraw = true;
  } else if (buttonTriggered(btnToggle, nowMs)) {
    playInteractionSound();
    taskData.tasks[selectedTaskIndex].toggle();
    updateTaskCompletedCount();
    saveTaskDataToEEPROM();
    needsRedraw = true;
  } else if (buttonTriggered(btnDown, nowMs)) {
    playInteractionSound();
    if (selectedTaskIndex < TASK_COUNT - 1) {
      selectedTaskIndex++;
    }
    needsRedraw = true;
  }

  if (isDisplayReady && needsRedraw) {
    renderDisplay();
    needsRedraw = false;
  }
}

void initButtons() {
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }
}

void initOled() {
  if (display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    isDisplayReady = true;
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    renderDisplay();
  }
}

void updateTaskCompletedCount() {
  uint8_t count = 0;

  for (uint8_t i = 0; i < TASK_COUNT; i++) {
    if (taskData.tasks[i].completed) {
      count++;
    }
  }

  taskCompletedCount = count;
}
