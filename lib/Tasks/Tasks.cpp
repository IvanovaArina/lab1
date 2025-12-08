#include <Arduino_FreeRTOS.h>
#include <stdio.h>

#include "Tasks.h"
#include "KeyPadHandler.h"
#include "LcdHandler.h"

#include "SensorHandler.h"
#include "RelayHandler.h"
#include "ControlLogic.h"

// -----------------------------
// Task: Keypad → изменение SetPoint
// -----------------------------
static void TaskKeypad(void *p) {
    for (;;) {
        int c = getchar();
        if (c > 0) {
            switch ((char)c) {
                case '2': control_set_setpoint(control_get_setpoint() + 1); break;
                case '8': control_set_setpoint(control_get_setpoint() - 1); break;
                case '5': control_set_setpoint(25); break;
                case '0': control_set_setpoint(0);  break;
                default: break;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

// -----------------------------
// Task: Sensor + Control logic
// -----------------------------
static void TaskControl(void *p) {
    for (;;) {
        int t = sensor_read_temperature();
        control_update(t);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

// -----------------------------
// Task: LCD output
// -----------------------------
static void TaskLCD(void *p) {
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        int sp = control_get_setpoint();
        int t  = sensor_read_temperature();
        int st = relay_get_state();

        printf("SP=%2dC\n", sp);
        printf("T=%2dC %s", t, st ? "ON " : "OFF");

        vTaskDelayUntil(&last, pdMS_TO_TICKS(400));
    }
}

// -----------------------------
// tasks_start()
// -----------------------------
void tasks_start(void) {
    xTaskCreate(TaskKeypad,  "KEYPAD", 256, NULL, 2, NULL);
    xTaskCreate(TaskControl, "CTRL",   256, NULL, 2, NULL);
    xTaskCreate(TaskLCD,     "LCD",    256, NULL, 1, NULL);
}
