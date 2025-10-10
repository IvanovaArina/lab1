#include <Arduino.h>
#include <stdio.h>
#include <string.h>
#include "KeyPadHandler.h"
#include "LcdHandler.h"
#include "LedHandler.h"
#include "Commands.h"
#include "constants.h"

// Максимальная длина буфера для кода (CODE_LENGTH + нулевой терминатор)
#define MAX_CODE_LENGTH (CODE_LENGTH + 1)

void setup() {
    // Инициализация компонентов
    led_init();     // Инициализация светодиодов
    keypad_init();  // Инициализация клавиатуры
    lcd_init();     // Инициализация LCD

    // Вывод начального сообщения
    printf("Enter code:\n");
}

void loop() {
    char input_code[MAX_CODE_LENGTH] = {0}; // Буфер для введённого кода
    int pos = 0;

    // Очистка LCD и вывод приглашения
    lcd_init(); // Повторная инициализация для очистки экрана
    printf("Enter code:\n");

    // Считывание кода с клавиатуры
    while (pos < CODE_LENGTH) {
        int c = getchar(); // Считываем символ
        if (c == '*' || c == '#') break; // Завершение ввода при нажатии * или #
        if (c != 0) {
            input_code[pos++] = (char)c;
            printf("%c", c); // Отображаем введённый символ на LCD
        }
    }
    input_code[pos] = '\0'; // Завершаем строку

    // Проверка кода
    if (check_code(input_code)) {
        // Правильный код
        led_green_on();
        lcd_init(); // Очистка экрана
        printf("Code correct!\n");
    } else {
        // Неправильный код
        led_red_on();
        lcd_init(); // Очистка экрана
        printf("Code wrong!\n");
    }

    // Пауза для отображения результата
    delay(2000);

    // Выключаем светодиоды перед следующим циклом
    led_off();
}