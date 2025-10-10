#ifndef  LCD_HANDLER_H
#define  LCD_HANDLER_H
#include <stdio.h>

void lcd_init(void);
int lcd_putchar(char c, FILE *stream); // for FDEV_SETUP_STREAM
#endif