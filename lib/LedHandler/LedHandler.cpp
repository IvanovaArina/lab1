#include "LedHandler.h"
#include <Arduino.h>
#include "constants.h"

static uint8_t led_pin;

void led_init(uint8_t pin) {
    led_pin = pin;
    pinMode(led_pin, OUTPUT);
    digitalWrite(led_pin, LOW);
}

void led_set(bool on) {
    digitalWrite(led_pin, on ? HIGH : LOW);
}