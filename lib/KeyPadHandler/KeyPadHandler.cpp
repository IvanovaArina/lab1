#include "KeyPadHandler.h"
#include <Arduino.h>
#include "constants.h"

static const char keymap[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

static const uint8_t rowPins[4] = { KP_R1, KP_R2, KP_R3, KP_R4 };
static const uint8_t colPins[4] = { KP_C1, KP_C2, KP_C3, KP_C4 };
static FILE keypad_stdin;

void keypad_init(void){
    // rows -> outputs (HIGH idle)
    for (int i = 0; i < 4; ++i) {
        pinMode(rowPins[i], OUTPUT);
        digitalWrite(rowPins[i], HIGH);
    }
    // cols -> inputs with pullup
    for (int j = 0; j < 4; ++j) {
        pinMode(colPins[j], INPUT_PULLUP);
    }
    fdev_setup_stream(&keypad_stdin, NULL, keypad_get_char, _FDEV_SETUP_READ);
    stdin = &keypad_stdin; // redirect stdin to keypad
}

char keypad_get_key(void) {// returns 0 if no key pressed, otherwise the char
    for (int r = 0; r < 4; ++r) {
        // activate this row
        digitalWrite(rowPins[r], LOW);
        // small delay to allow signals to settle
        delayMicroseconds(50);

        for (int c = 0; c < 4; ++c) {
            int val = digitalRead(colPins[c]);
            if (val == LOW) { // pressed (because pullup -> LOW)
                // wait for release (debounce)
                delay(20);
                while (digitalRead(colPins[c]) == LOW) {
                    // busy-wait until release
                }
                // deactivate row
                digitalWrite(rowPins[r], HIGH);
                return keymap[r][c];
            }
        }

        // deactivate row
        digitalWrite(rowPins[r], HIGH);
    }
    return 0;
}

int keypad_get_char(FILE *stream) {
    char k = keypad_get_key();  // НЕ блокирующая функция
    if (k == 0)
        return _FDEV_EOF;       // НЕТ СИМВОЛА -> stdin ничего не получил
    return (int)k;              // есть символ
} // for FDEV_SETUP_STREAM
