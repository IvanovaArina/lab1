#include "fsm.h"
#include <stdio.h>  // если будет printf


static State state;

void fsm_init() {
    state = STATE_OFF;
}

void fsm_update(bool buttonPressed) {
    if (buttonPressed) {
        if (state == STATE_OFF) {
            state = STATE_ON;
            printf("Переход в состояние: ON\n\r");
        } else {
            state = STATE_OFF;
            printf("Переход в состояние: OFF\n\r");
        }
    }
}

State fsm_getState() {
    return state;
}
