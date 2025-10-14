#include "ButtonHandler.h"
#include "constants.h"


// --- Последние состояния для антидребезга ---
static bool lastToggle = HIGH;
static bool lastInc = HIGH;
static bool lastDec = HIGH;

// --- Инициализация кнопок ---
void button_init(void) {
    pinMode(BTN_TOGGLE, INPUT_PULLUP);
    // pinMode(BTN_INC, INPUT_PULLUP);
    // pinMode(BTN_DEC, INPUT_PULLUP);
}

// --- Проверка кнопки TOGGLE ---
int button_toggle_pressed(void) {
    bool current = digitalRead(BTN_TOGGLE);
    int pressed = 0;
    if (current == LOW && lastToggle == HIGH) {
        pressed = 1;
        delay(50);
    }
    lastToggle = current;
    return pressed;
}

// --- Проверка кнопки INC ---
int button_inc_pressed(void) {
    bool current = digitalRead(BTN_INC);
    int pressed = 0;
    if (current == LOW && lastInc == HIGH) {
        pressed = 1;
        delay(50);
    }
    lastInc = current;
    return pressed;
}

// --- Проверка кнопки DEC ---
int button_dec_pressed(void) {
    bool current = digitalRead(BTN_DEC);
    int pressed = 0;
    if (current == LOW && lastDec == HIGH) {
        pressed = 1;
        delay(50);
    }
    lastDec = current;
    return pressed;
}
