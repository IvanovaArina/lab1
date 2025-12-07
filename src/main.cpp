#include <Arduino.h>

#include "constants.h"
#include "LcdHandler.h"
#include "KeyPadHandler.h"
#include "RelayHandler.h"
#include "Commands.h"

void setup() {
    lcd_init();       // LCD ← stdout
    keypad_init();    // KeyPad ← stdin
    relay_init();
    commands_init();

    printf("Relay control\n");
}

void loop() {
    // читаем символ с клавиатуры
    char key = keypad_get_key();

    if (key == 0) return;  // нет нажатия

    if (key == 'A') {
        commands_process("relay on");
    }
    else if (key == 'B') {
        commands_process("relay off");
    }
    else {
        printf("Key: %c\n", key); // просто вывести на LCD
    }

    delay(150);
}
