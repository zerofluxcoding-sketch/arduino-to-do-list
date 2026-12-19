#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "Button/Button.h"
#include "TaskStorage/TaskStorage.h"
#include "DisplayUI/DisplayUI.h"
#include "Sound/Sound.h"

Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, DISPLAY_RESET_PIN);

Data taskData;

Button btnUp = {6, true, true};
Button btnToggle = {5, true, false};
Button btnDown = {4, true, true};

bool isDisplayReady = false;
bool needsRedraw = false;

uint8_t taskCompletedCount = 0;
uint8_t selectedTaskIndex = 0;

void initButtons();
void initOled();
void handleButtonInputs();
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
  handleButtonInputs();

  if (isDisplayReady && needsRedraw) {
    renderDisplay();
    needsRedraw = false;
  }
}

void initButtons() {
  pinMode(btnDown.pin, INPUT_PULLUP);
  pinMode(btnToggle.pin, INPUT_PULLUP);
  pinMode(btnUp.pin, INPUT_PULLUP);
}

void initOled() {
  if (display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    isDisplayReady = true;
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    renderDisplay();
  }
}

void handleButtonInputs() {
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
