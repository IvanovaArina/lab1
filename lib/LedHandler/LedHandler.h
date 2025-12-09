#ifndef LED_HANDLER_H
#define LED_HANDLER_H

#include <Arduino.h>

void led_init(uint8_t pin);
void led_set(bool on);

#endif