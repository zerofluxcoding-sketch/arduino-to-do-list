#include <Arduino.h>
#include <EEPROM.h>
#include "../Config.h"
#include "TaskStorage.h"

extern Data taskData;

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
