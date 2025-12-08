#include "LcdHandler.h"
#include <LiquidCrystal.h>
#include "constants.h"

// Создаём объект LiquidCrystal
static LiquidCrystal lcd(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
// Поток для LCD
static FILE lcd_stdout;

// Инициализация LCD
void lcd_init(void) {
    lcd.begin(16, 2); // Инициализация LCD 16x2
    lcd.clear();      // Очистка дисплея
    fdev_setup_stream(&lcd_stdout, lcd_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &lcd_stdout; // Перенаправляем stdout на LCD
}

// Вывод символа на LCD для FDEV_SETUP_STREAM
int lcd_putchar(char c, FILE *stream) {
    if (c == '\n') {
        lcd.setCursor(0, 1); // Переход на вторую строку при '\n'
    } else {
        lcd.write(c); // Вывод символа
    }
    return 0; // Успех
}
// ←←← НОВЫЕ ФУНКЦИИ
void lcd_home(void) {
    lcd.setCursor(0, 0);
}

void lcd_clear_line(uint8_t line) {
    lcd.setCursor(0, line);
    lcd.print("                "); // 16 пробелов
    lcd.setCursor(0, line);
}
