#include "ConsecutiveOS.h"

// --- Глобальные состояния (локальные для этого модуля) ---
static bool redLedState = false;
static bool greenLedState = false;
static int blinkDelay = 500;
static unsigned long lastBlink = 0;

// --- Инициализация ---
void tasks_init(void) {
    redLedState = false;
    greenLedState = false;
    blinkDelay = 500;
    lastBlink = 0;
}

// --- Задача 1: переключение красного LED ---
void task_toggleLed(void) {
    if (button_toggle_pressed()) {
        redLedState = !redLedState;
        if (redLedState)
            led_red_on();
        else
            led_off();
    }
}

// --- Задача 2: мигающий зелёный LED ---
void task_blinkLed(void) {
    if (!redLedState) {
        unsigned long now = millis();
        if (now - lastBlink >= blinkDelay) {
            greenLedState = !greenLedState;
            if (greenLedState)
                led_green_on();
            else
                led_off();
            lastBlink = now;
        }
    } else {
        led_red_on();
    }
}

// --- Задача 3: изменение скорости мигания ---
void task_adjustDelay(void) {
    if (button_inc_pressed()) {
        blinkDelay += 100;
        if (blinkDelay > 2000) blinkDelay = 2000;
    }
    if (button_dec_pressed()) {
        blinkDelay -= 100;
        if (blinkDelay < 100) blinkDelay = 100;
    }
}

// --- Задача 4: отчёт каждую секунду ---
void task_idleReport(void) {
    static unsigned long lastReport = 0;
    if (millis() - lastReport > 1000) {
        printf("Red LED: %s | Green LED: %s | Blink Delay: %d ms\r\n",
               redLedState ? "ON" : "OFF",
               greenLedState ? "ON" : "OFF",
               blinkDelay);
        lastReport = millis();
    }
}