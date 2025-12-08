#include <Arduino.h>
#include <stdio.h>

#include "KeyPadHandler.h"
#include "LcdHandler.h"

#include "SensorHandler.h"
#include "RelayHandler.h"
#include "ControlLogic.h"

#include "Tasks.h"

/*
 * Клавиатура 4×4 — управление SetPoint (SP):
 *
 *    '2' — увеличить SP на 1
 *    '8' — уменьшить SP на 1
 *
 *    '5' — сброс SP = 25 (значение по умолчанию)
 *    '0' — установить SP = 0
 *
 * Остальные клавиши игнорируются.
 *
 * Примечание:
 *   Значение SP ограничено диапазоном 0…99.
 *   После изменения SetPoint система автоматически
 *   применяет алгоритм ON/OFF с гистерезисом.
 */


void setup() {
  

    keypad_init();     // stdin = keypad
    lcd_init();        // stdout = LCD
    sensor_init();
    relay_init();

    printf("SetPoint\nReady");

    tasks_start();
}

void loop() {
    // FreeRTOS работает сам
}
