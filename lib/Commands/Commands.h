#ifndef COMMANDS_H
#define COMMANDS_H

#include <stdbool.h>

void commands_init(void);
bool commands_process(const char *input);
int check_code(const char *buf); // Исправлено: check_сode -> check_code

#endif