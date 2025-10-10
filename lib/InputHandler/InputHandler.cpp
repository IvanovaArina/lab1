#include "InputHandler.h"
#include "Commands.h"
#include "constants.h"
#include <Arduino.h>
#include <stdio.h>


// FILE объекты для привязки stdio к нашим функциям
static FILE serial_stdout;
static FILE serial_stdin;

// Перенаправляем printf → Serial
int serial_putchar(char c, FILE *f) {
    Serial.write((uint8_t)c);
    return 0;
}

int serial_getchar(FILE *stream) {
    int c = -1;
    while (c == -1) {
        if (Serial.available()) {
            c = Serial.read();
            if (c == '\r') c = '\n'; // заменяем CR на LF
        }
    }
    return c;
}

void io_init(void) {
    
    Serial.begin(SERIAL_BAUD);
    fdev_setup_stream(&serial_stdout, serial_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &serial_stdout;
    fdev_setup_stream(&serial_stdin, NULL, serial_getchar, _FDEV_SETUP_READ);
    stdin = &serial_stdin;
}
// Удобная функция чтения строки (до '\n'), использует getchar() => stdin
int readLine(char *buf, int maxlen) {
  int i = 0;
  int c;
  while (i < maxlen - 1) {
    c = getchar(); 
    //if (c == '\r') continue;      // игнорируем CR (возврат каретки)
    if (c == '\n' || c == EOF) break; // на LF или EOF — строка завершена
    buf[i++] = (char)c;
  }
  buf[i] = '\0';
  return i;
}

void input_loop(void) {
    char line[LINE_MAX];
        readLine(line, LINE_MAX); // блокируется до ввода строки
        commands_process(line);// Сравниваем всю строку с константами
    
}




