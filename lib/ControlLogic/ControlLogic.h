#ifndef CONTROL_LOGIC_H
#define CONTROL_LOGIC_H

void control_set_setpoint(int sp);
int  control_get_setpoint(void);

void control_update(int currentTemperature);

#endif
