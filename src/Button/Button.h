#pragma once
#include <Arduino.h>

const uint8_t DEBOUNCE_MS = 25;
const uint16_t HOLD_DELAY_MS = 225;
const uint8_t REPEAT_INTERVAL_MS = 250;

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

bool readRawPress(const Button& b);
bool buttonTriggered(Button& b, uint32_t nowMs);
