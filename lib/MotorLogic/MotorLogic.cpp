#include "MotorLogic.h"

static int motor_power_percent = 0;
static int motor_direction = 0;   // -1, 0, 1

int motor_get_power(void) {
    return motor_power_percent;
}

int motor_get_direction(void) {
    return motor_direction;
}

void motor_set_percent(int value) {
    if (value > 100) value = 100;
    if (value < -100) value = -100;

    if (value == 0) {
        motor_direction = 0;
        motor_power_percent = 0;
    } else if (value > 0) {
        motor_direction = 1;
        motor_power_percent = value;
    } else {
        motor_direction = -1;
        motor_power_percent = value;
    }
}

void motor_stop(void) {
    motor_direction = 0;
    motor_power_percent = 0;
}

void motor_set_max(void) {
    if (motor_direction == 0) {
        motor_direction = 1;
        motor_power_percent = 100;
    } else if (motor_direction > 0) {
        motor_power_percent = 100;
    } else {
        motor_power_percent = -100;
    }
}

void motor_inc(void) {
    int p = motor_power_percent;

    if (p == 0) {
        motor_direction = 1;
        motor_power_percent = 10;
        return;
    }

    if (p > 0) {
        p += 10; if (p > 100) p = 100;
        motor_power_percent = p;
        motor_direction = 1;
    } else {
        p -= 10; if (p < -100) p = -100;
        motor_power_percent = p;
        motor_direction = -1;
    }
}

void motor_dec(void) {
    int p = motor_power_percent;

    if (p > 0) {
        p -= 10; if (p < 0) p = 0;
        motor_power_percent = p;
        if (p == 0) motor_direction = 0;
    } else if (p < 0) {
        p += 10; if (p > 0) p = 0;
        motor_power_percent = p;
        if (p == 0) motor_direction = 0;
    }
}
