#include <Arduino.h>
#include "Sound.h"
#include "Config.h"

void playInteractionSound() {
  tone(BUZZER_PIN, INTERACTION_HZ, BUZZER_DURATION);
}
