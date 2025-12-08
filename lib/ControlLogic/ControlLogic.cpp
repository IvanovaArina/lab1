#include "ControlLogic.h"
#include "RelayHandler.h"
#include "constants.h"

#define HYSTERESIS 5

static int setPoint = 25;

void control_set_setpoint(int sp) {
    if (sp < 0) sp = 0;
    if (sp > 99) sp = 99;
    setPoint = sp;
}

int control_get_setpoint(void) {
    return setPoint;
}

void control_update(int t) {

    int low  = setPoint - HYSTERESIS;
    int high = setPoint + HYSTERESIS;

    if (t < low) {
        relay_on();
    } 
    else if (t > high) {
        relay_off();
    }
}
