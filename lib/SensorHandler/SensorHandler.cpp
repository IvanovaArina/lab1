#include <Arduino.h>
#include "SensorHandler.h"
#include "constants.h"

#define POT_PIN A0
#define RAW_MIN 0
#define RAW_MAX 1023
#define VAL_MIN 0
#define VAL_MAX 100

void sensor_init(void) {
    pinMode(POT_PIN, INPUT);
}

int sensor_read(void) {
    int raw = analogRead(POT_PIN);
    return map(raw, RAW_MIN, RAW_MAX, VAL_MIN, VAL_MAX);
}