#include "lights.h"
#include "config.h"
#include <Arduino.h>

void setLightsEW(bool green, bool yellow, bool red) {
  digitalWrite(EW_GREEN_PIN,  green ? HIGH : LOW);
  digitalWrite(EW_YELLOW_PIN, yellow ? HIGH : LOW);
  digitalWrite(EW_RED_PIN,    red   ? HIGH : LOW);
}

void setLightsNS(bool green, bool yellow, bool red) {
  digitalWrite(NS_GREEN_PIN,  green ? HIGH : LOW);
  digitalWrite(NS_YELLOW_PIN, yellow ? HIGH : LOW);
  digitalWrite(NS_RED_PIN,    red   ? HIGH : LOW);
}
