#include "RelayHandler.h"
#include "constants.h"
#include <Arduino.h>

static bool relayState = false;

void relay_init(void) {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
}

void relay_on(void) {
    digitalWrite(RELAY_PIN, HIGH);
    relayState = true;
}

void relay_off(void) {
    digitalWrite(RELAY_PIN, LOW);
    relayState = false;
}

bool relay_state(void) {
    return relayState;
}
