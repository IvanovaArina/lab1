#include "fsm.h"
#include "lights.h"
#include <Arduino_FreeRTOS.h>
#include <Arduino.h>

void printState(const char *name) {
  Serial.print("STATE: ");
  Serial.println(name);
}

void fsm_tick(TrafficState &state)
{
    switch (state) {
      case STATE_EW_GREEN_NS_RED:
        setLightsEW(true, false, false);
        setLightsNS(false, false, true);
        break;

      case STATE_EW_YELLOW_NS_RED:
        setLightsEW(false, true, false);
        setLightsNS(false, false, true);
        break;

      case STATE_ALL_RED_TO_NS:
        setLightsEW(false, false, true);
        setLightsNS(false, false, true);
        break;

      case STATE_EW_RED_NS_GREEN:
        setLightsEW(false, false, true);
        setLightsNS(true, false, false);
        break;

      case STATE_EW_RED_NS_YELLOW:
        setLightsEW(false, false, true);
        setLightsNS(false, true, false);
        break;

      case STATE_ALL_RED_TO_EW:
        setLightsEW(false, false, true);
        setLightsNS(false, false, true);
        break;
    }
}
