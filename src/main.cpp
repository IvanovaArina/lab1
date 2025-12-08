#include <Arduino.h>
#include <stdio.h>

#include "KeyPadHandler.h"
#include "LcdHandler.h"
#include "MotorDriver.h"
#include "MotorLogic.h"
#include "Tasks.h"

void setup(void) {
  /*
 * Управление двигателем через клавиатуру (Keypad):
 *
 *   '1'  → Установить мощность -100% (движение назад)
 *   '3'  → Установить мощность +100% (движение вперёд)
 *
 *   '2'  → Увеличить мощность на +10%   (motor inc)
 *   '8'  → Уменьшить мощность на -10%   (motor dec)
 *
 *   '5'  → Немедленная остановка двигателя (motor stop)
 *
 *   'A'  → Установить максимальную мощность (100%) в текущем направлении
 *   '0'  → Установить мощность 0% (эквивалентно stop, но сохраняет направление)
 *
 * Остальные клавиши — игнорируются.
 */
    keypad_init();    // stdin = keypad
    lcd_init();       // stdout = LCD

    printf("Motor ctrl\nUse keypad");

    motor_driver_init();
    motor_set_percent(0);

    tasks_start();
}

void loop(void) {
    // пусто — FreeRTOS работает
}
