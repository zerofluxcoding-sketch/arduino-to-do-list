#include <Arduino.h>
#include "../Config.h"
#include "Sound.h"

void playInteractionSound() {
  tone(BUZZER_PIN, INTERACTION_HZ, BUZZER_DURATION);
}
