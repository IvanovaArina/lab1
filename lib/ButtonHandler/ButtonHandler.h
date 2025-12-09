#ifndef BUTTON_HANDLER_H
#define BUTTON_HANDLER_H

#include <Arduino.h>

void button_init(uint8_t pin);
bool button_read();  // возвращает true один раз за нажатие

#endif
