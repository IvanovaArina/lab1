#ifndef MOTOR_LOGIC_H
#define MOTOR_LOGIC_H

void motor_set_percent(int value);
void motor_stop(void);
void motor_set_max(void);
void motor_inc(void);
void motor_dec(void);

int motor_get_power(void);
int motor_get_direction(void);

#endif
