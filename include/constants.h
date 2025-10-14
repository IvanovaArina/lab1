#ifndef CONSTANTS_H
#define CONSTANTS_H

#define LED_PIN 13
#define LINE_MAX 64
#define SERIAL_BAUD 9600
#define CMD_LED_ON "led on"
#define CMD_LED_OFF "led off"


// LED pins (Arduino analog pins A13, A14 correspond to PF6, PF7)
#define LED_RED_PIN   13
#define LED_GREEN_PIN 12

// LCD pins (по твоей схеме)
#define LCD_RS 12
#define LCD_E  11
#define LCD_D4 10
#define LCD_D5 9
#define LCD_D6 8
#define LCD_D7 7

// Keypad pins (R1-R4, C1-C4)
#define KP_R1 14
#define KP_R2 15
#define KP_R3 16
#define KP_R4 17
#define KP_C1 18
#define KP_C2 19
#define KP_C3 20
#define KP_C4 21

#define CORRECT_CODE "1234"
#define CODE_LENGTH  4

// --- Пины кнопок ---
#define BTN_TOGGLE 2
#define BTN_INC    4
#define BTN_DEC    3



#define LDR_PIN A13   // аналоговый вход для LDR


#endif
