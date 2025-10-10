#ifndef KEY_PAD_HANDLER_H
#define KEY_PAD_HANDLER_H
#include <stdio.h>

void keypad_init(void);
char keypad_get_key(void);
int keypad_get_char(FILE *stream); // for FDEV_SETUP_STREAM

#endif