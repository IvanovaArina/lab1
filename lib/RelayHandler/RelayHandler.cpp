#include <Arduino.h>
#include "RelayHandler.h"
#include "constants.h"

#define RELAY_PIN 6

static int relayState = 0;

void relay_init(void) {
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
    relayState = 0;
}

void relay_on(void) {
    digitalWrite(RELAY_PIN, HIGH);
    relayState = 1;
}

void relay_off(void) {
    digitalWrite(RELAY_PIN, LOW);
    relayState = 0;
}

int relay_get_state(void) {
    return relayState;
}
