#include "ButtonHandler.h"

static uint8_t button_pin;

static bool lastButtonState = LOW;
static bool debouncedState = LOW;

static unsigned long lastDebounceTime = 0;
static const unsigned long debounceDelay = 50;

void button_init(uint8_t pin) {
    button_pin = pin;
    pinMode(button_pin, INPUT);  // по твоей схеме
}

bool button_read() {
    bool reading = digitalRead(button_pin); // HIGH = нажата

    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    if (millis() - lastDebounceTime > debounceDelay) {
        if (reading != debouncedState) {
            debouncedState = reading;

            if (debouncedState == HIGH) {
                lastButtonState = reading;
                return true;
            }
        }
    }

    lastButtonState = reading;
    return false;
}
