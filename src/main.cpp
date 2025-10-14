#include <Arduino.h>
#include "LedHandler.h"
#include "InputHandler.h"
#include "ButtonHandler.h"
#include "ConsecutiveOS.h"
#include "constants.h"

void setup() {
    io_init();
    led_init();
    button_init();
    tasks_init();

    printf("System initialized.\r\n");
}

void loop() {
    task_toggleLed();
    task_blinkLed();
    task_adjustDelay();
    task_idleReport();
}
