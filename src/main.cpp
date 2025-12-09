#include <Arduino.h>
#include "fsm.h"
#include "ButtonHandler.h"
#include "LedHandler.h"
#include "InputHandler.h"

const int LED_PIN = 13;
const int BUTTON_PIN = 2;

void setup() {
    io_init();

    led_init(LED_PIN);
    button_init(BUTTON_PIN);
    fsm_init();

    printf("=== Лаба 6.1: FSM Button-LED ===\n\r");
    printf("Состояние: OFF\n\r");
}

void loop() {
    bool pressed = button_read();  // debounce
    fsm_update(pressed);

    led_set(fsm_getState() == STATE_ON);
}
