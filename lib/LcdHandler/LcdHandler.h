#ifndef  LCD_HANDLER_H
#define  LCD_HANDLER_H
#include <stdio.h>

void lcd_init(void);
int lcd_putchar(char c, FILE *stream); // for FDEV_SETUP_STREAM
void lcd_home(void);          // возвращает курсор в 0,0
void lcd_clear_line(uint8_t line);  // бонус — затереть строку пробелами
#endif