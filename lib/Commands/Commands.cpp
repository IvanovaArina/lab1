#include "Commands.h"
#include "constants.h"
#include <Arduino.h>
#include <stdio.h>
#include <string.h>



bool commands_process(const char *input) {
    if (strcasecmp(input, CMD_LED_ON) == 0) {
        digitalWrite(LED_PIN, HIGH);
        printf("LED turned ON\r\n");
        return true;
    }
    else if (strcasecmp(input, CMD_LED_OFF) == 0) {
        digitalWrite(LED_PIN, LOW);
        printf("LED turned OFF\r\n");
        return true;
    }
    else {
        printf("Unknown command: %s\r\n", input);
        return false;
    }

    
}
//LAB2
int check_code(const char *buf) {
    if (buf == NULL) return 0;
    return (strncmp(buf, CORRECT_CODE, CODE_LENGTH) == 0) ? 1 : 0;
}
