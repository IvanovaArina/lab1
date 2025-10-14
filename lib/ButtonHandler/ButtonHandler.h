#ifndef BUTTON_HANDLER_H
#define BUTTON_HANDLER_H

#include <Arduino.h>
#include "constants.h"

// Инициализация кнопок
void button_init(void);

// Проверка событий нажатия (возвращают 1 при новом нажатии)
int button_toggle_pressed(void);
int button_inc_pressed(void);
int button_dec_pressed(void);

#endif
