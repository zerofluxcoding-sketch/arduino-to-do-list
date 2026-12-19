#include <Arduino.h>
#include <Wire.h>
#include <EEPROM.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "DisplayUI.h"
#include "Sound.h"

Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, DISPLAY_RESET_PIN);

Data taskData;

bool isDisplayReady = false;
bool needsRedraw = false;
uint32_t lastInputCheckMs = 0;
uint8_t taskCompletedCount = 0;
uint8_t selectedTaskIndex = 0;

void initButtons();
void initOled();
void loadTaskDataFromEEPROM();
void saveTaskDataToEEPROM();
void setDefaultTask(uint8_t index, const char* title, bool completed);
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
  uint32_t nowMs = millis();

  if (nowMs - lastInputCheckMs >= INPUT_INTERVAL_MS) {
    lastInputCheckMs = nowMs;
    handleButtonInputs();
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

void setDefaultTask(uint8_t index, const char* title, bool completed) {
  if (index >= TASK_COUNT) {
    return;
  }

  strncpy(taskData.tasks[index].title, title, TITLE_TEXT_LENGTH - 1);
  taskData.tasks[index].title[TITLE_TEXT_LENGTH - 1] = '\0';
  taskData.tasks[index].completed = completed;
}

void loadTaskDataFromEEPROM() {
  EEPROM.get(EEPROM_START_ADDR, taskData);

  if (taskData.magicKey != EEPROM_MAGIC_KEY) {
    taskData.magicKey = EEPROM_MAGIC_KEY;

    setDefaultTask(0, "Pray Fajr", false);
    setDefaultTask(1, "Take Walk", false);
    setDefaultTask(2, "Pray Dhuhr", false);
    setDefaultTask(3, "Take Nap", false);
    setDefaultTask(4, "Pray Asr", false);
    setDefaultTask(5, "Exercise", false);
    setDefaultTask(6, "Pray Magrib", false);
    setDefaultTask(7, "Do Homework", false);
    setDefaultTask(8, "Pray Isha", false);
    setDefaultTask(9, "Read Quran", false);

    saveTaskDataToEEPROM();
  }
}

void saveTaskDataToEEPROM() {
  EEPROM.put(EEPROM_START_ADDR, taskData);
}

void handleButtonInputs() {
  if (digitalRead(BUTTON_PINS[0]) == LOW) {
    playInteractionSound();
    if (selectedTaskIndex > 0) {
      selectedTaskIndex--;
    }
    needsRedraw = true;
  } else if (digitalRead(BUTTON_PINS[1]) == LOW) {
    playInteractionSound();
    taskData.tasks[selectedTaskIndex].toggle();
    updateTaskCompletedCount();
    saveTaskDataToEEPROM();
    needsRedraw = true;
  } else if (digitalRead(BUTTON_PINS[2]) == LOW) {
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
