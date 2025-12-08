#include <Arduino_FreeRTOS.h>
#include <stdio.h>
#include "Tasks.h"
#include "MotorDriver.h"
#include "MotorLogic.h"
#include "KeyPadHandler.h"
#include "LcdHandler.h"

static void TaskCommand(void *p) {
    for (;;) {
        int c = getchar();
        if (c > 0) {
            switch (c) {
                case '1': motor_set_percent(-100); break;
                case '3': motor_set_percent(100); break;
                case '2': motor_inc(); break;
                case '8': motor_dec(); break;
                case '5': motor_stop(); break;
                case 'A':
                case 'a': motor_set_max(); break;
                case '0': motor_set_percent(0); break;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

static void TaskMotor(void *p) {
    for (;;) {
        motor_driver_apply();
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

static void TaskReporter(void *p) {
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        const char *dir =
            (motor_get_direction() > 0) ? "FWD" :
            (motor_get_direction() < 0) ? "BACK" :
                                          "STOP";

        printf("\nP=%4d%% %-5s", motor_get_power(), dir);

        vTaskDelayUntil(&last, pdMS_TO_TICKS(1000));
    }
}

void tasks_start(void) {
    xTaskCreate(TaskCommand,  "CMD",   256, NULL, 2, NULL);
    xTaskCreate(TaskMotor,    "MOTOR", 256, NULL, 2, NULL);
    xTaskCreate(TaskReporter, "REP",   256, NULL, 1, NULL);
}
