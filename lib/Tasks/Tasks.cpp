#include <Arduino_FreeRTOS.h>
#include <stdio.h>
#include <Arduino.h>

#include "Tasks.h"
#include "KeyPadHandler.h"
#include "LcdHandler.h"
#include "SensorHandler.h"
#include "MotorController.h"
#include "PidController.h"

static void TaskKeypad(void *p)
{
    for (;;) {
        int c = getchar();
        if (c > 0) pid_key((char)c);
        vTaskDelay(pdMS_TO_TICKS(60));
    }
}

static void TaskControl(void *p)
{
    for (;;) {
        int pv = sensor_read();
        int sp = pid_get_sp();
        int out = pid_compute(sp, pv);

        motor_apply(out);

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

static void TaskLCD(void *p)
{
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        lcd_home();
        printf("SP=%3d\n", pid_get_sp());
        printf("PV=%3d OUT=%3d", sensor_read(), pid_get_out());

        vTaskDelayUntil(&last, pdMS_TO_TICKS(300));
    }
}

static void TaskPlotter(void *p)
{
    TickType_t last = xTaskGetTickCount();

    for (;;) {
        Serial.print(pid_get_sp());
        Serial.print(",");
        Serial.print(sensor_read());
        Serial.print(",");
        Serial.println(pid_get_out());

        vTaskDelayUntil(&last, pdMS_TO_TICKS(50));
    }
}

void tasks_start()
{
    sensor_init();
    motor_init();
    pid_init();

    xTaskCreate(TaskKeypad,  "KEY",  256, NULL, 2, NULL);
    xTaskCreate(TaskControl, "CTRL", 256, NULL, 3, NULL);
    xTaskCreate(TaskLCD,     "LCD",  256, NULL, 1, NULL);
    xTaskCreate(TaskPlotter, "PLOT", 256, NULL, 1, NULL);
}
