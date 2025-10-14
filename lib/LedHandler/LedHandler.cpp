#include "LedHandler.h"
#include <Arduino.h>
#include "constants.h"

void led_init(void) {
    pinMode(LED_RED_PIN, OUTPUT);
    //pinMode(LED_GREEN_PIN, OUTPUT);
    //led_off();
}

void led_red_on(void) {
    digitalWrite(LED_RED_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
}

void led_green_on(void) {
    digitalWrite(LED_GREEN_PIN, HIGH);
    digitalWrite(LED_RED_PIN, LOW);
}

void led_off(void) {
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, LOW);
}