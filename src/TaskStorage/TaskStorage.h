#pragma once
#include <Arduino.h>
#include "../Config.h"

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

void setDefaultTask(uint8_t index, const char* title, bool completed);
void loadTaskDataFromEEPROM();
void saveTaskDataToEEPROM();
