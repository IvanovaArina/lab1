#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

void pid_init(void);

int pid_compute(int sp, int pv);
void pid_key(char k);

int pid_get_sp(void);
int pid_get_out(void);

#endif
