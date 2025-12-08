#include <Arduino.h>
#include "MotorController.h"

#define MOTOR_FWD_PIN  6
#define MOTOR_BACK_PIN 5
#define MOTOR_PWM_PIN  4
#define DEAD_ZONE      10
#define PWM_MAX        255

void motor_init(void)
{
    pinMode(MOTOR_FWD_PIN, OUTPUT);
    pinMode(MOTOR_BACK_PIN, OUTPUT);
    pinMode(MOTOR_PWM_PIN, OUTPUT);

    digitalWrite(MOTOR_FWD_PIN, LOW);
    digitalWrite(MOTOR_BACK_PIN, LOW);
    analogWrite(MOTOR_PWM_PIN, 0);
}

void motor_apply(int u)
{
    int abs_u = abs(u);

    // Dead zone
    if (abs_u < DEAD_ZONE) {
        digitalWrite(MOTOR_FWD_PIN, LOW);
        digitalWrite(MOTOR_BACK_PIN, LOW);
        analogWrite(MOTOR_PWM_PIN, 0);
        return;
    }

    if (u > 0) {
        digitalWrite(MOTOR_FWD_PIN, HIGH);
        digitalWrite(MOTOR_BACK_PIN, LOW);
    } else {
        digitalWrite(MOTOR_FWD_PIN, LOW);
        digitalWrite(MOTOR_BACK_PIN, HIGH);
    }

    if (abs_u > PWM_MAX) abs_u = PWM_MAX;
    analogWrite(MOTOR_PWM_PIN, abs_u);
}
