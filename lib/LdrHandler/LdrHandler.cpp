#include "LDRHandler.h"
#include <Arduino.h>
#include "constants.h"

void ldr_init(void) {
    pinMode(LDR_PIN, INPUT);
}
