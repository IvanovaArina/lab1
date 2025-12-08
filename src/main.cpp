#include <Arduino.h>
#include "Tasks.h"
#include "KeyPadHandler.h"
#include "LcdHandler.h"

void setup()
{
    Serial.begin(115200);
    keypad_init();
    lcd_init();
    tasks_start();
}

void loop() {}
