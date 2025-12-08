#include <Arduino.h>
#include "SensorHandler.h"
#include "constants.h"

#define POT_PIN A0

void sensor_init(void) {
    pinMode(POT_PIN, INPUT);
}

int sensor_read_temperature(void) {
    int raw = analogRead(POT_PIN);     // 0..1023
    return map(raw, 0, 1023, 0, 100);  // 0..100 °C
}
