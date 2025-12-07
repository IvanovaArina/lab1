#ifndef RELAY_HANDLER_H
#define RELAY_HANDLER_H

#include <stdbool.h>

void relay_init(void);
void relay_on(void);
void relay_off(void);
bool relay_state(void);

#endif
