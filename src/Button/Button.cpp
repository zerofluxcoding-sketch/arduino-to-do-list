#include "Button.h"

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
