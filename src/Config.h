#pragma once
#include <stdint.h>

const uint8_t EEPROM_MAGIC_KEY = 0x05;
const uint16_t EEPROM_START_ADDR = 0;

const uint8_t OLED_I2C_ADDR = 0x3C;
const uint8_t DISPLAY_WIDTH = 128;
const uint8_t DISPLAY_HEIGHT = 64;
const int8_t DISPLAY_RESET_PIN = -1;

const uint8_t CHAR_WIDTH = 6;
const uint8_t CHAR_HEIGHT = 8;
const uint8_t TITLE_BAR_HEIGHT = 16;
const uint8_t SUMMARY_BAR_WIDTH = 32;
const uint8_t MARGIN = 4;

const uint8_t BUTTON_COUNT = 3;
const int8_t BUTTON_PINS[BUTTON_COUNT] = { 4, 3, 2 };

const uint32_t WIRE_TIMEOUT_MS = 3000;
const uint8_t INPUT_INTERVAL_MS = 200;

const uint8_t BUZZER_PIN = 12;

const uint16_t INTERACTION_HZ = 2000;
const uint8_t BUZZER_DURATION = (INPUT_INTERVAL_MS / 10) * 9;  // 90% of INPUT_INTERVAL_MS

const uint8_t TITLE_TEXT_LENGTH = 16;
const uint8_t TASK_COUNT = 10;
const uint8_t VISIBLE_TASK_COUNT = 3;
