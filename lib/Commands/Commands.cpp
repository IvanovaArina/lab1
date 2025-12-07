#include "Commands.h"
#include "constants.h"
#include "RelayHandler.h"

#include <Arduino.h>
#include <stdio.h>
#include <string.h>

void commands_init(void) {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
}

bool commands_process(const char *input) {

    // LED
    if (strcasecmp(input, CMD_LED_ON) == 0) {
        digitalWrite(LED_PIN, HIGH);
        printf("LED turned ON\n");
        return true;
    }
    if (strcasecmp(input, CMD_LED_OFF) == 0) {
        digitalWrite(LED_PIN, LOW);
        printf("LED turned OFF\n");
        return true;
    }

    // RELAY
    if (strcasecmp(input, "relay on") == 0) {
        relay_on();
        printf("Relay: ON\n");
        return true;
    }
    if (strcasecmp(input, "relay off") == 0) {
        relay_off();
        printf("Relay: OFF\n");
        return true;
    }

    printf("Unknown command: %s\n", input);
    return false;
}

int check_code(const char *buf) {
    if (buf == NULL) return 0;
    return (strncmp(buf, CORRECT_CODE, CODE_LENGTH) == 0) ? 1 : 0;
}
