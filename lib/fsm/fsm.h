#ifndef FSM_H
#define FSM_H

enum State {
    STATE_OFF = 0,
    STATE_ON  = 1
};

void fsm_init();
void fsm_update(bool buttonPressed);
State fsm_getState();

#endif
