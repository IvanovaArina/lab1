#include <Arduino.h>
#include "MotorDriver.h"
#include "MotorLogic.h"

// Пины для LED-эмуляции
#define LED_FORWARD_PIN   4
#define LED_BACKWARD_PIN  5
#define LED_PWM_PIN       6

static uint8_t map_power_to_pwm(int p) {
    if (p < 0) p = -p;
    if (p <= 0) return 0;
    if (p >= 100) return 255;
    return (uint8_t)((p * 255L) / 100L);
}

void motor_driver_init(void) {
    pinMode(LED_FORWARD_PIN, OUTPUT);
    pinMode(LED_BACKWARD_PIN, OUTPUT);
    pinMode(LED_PWM_PIN, OUTPUT);

    digitalWrite(LED_FORWARD_PIN, LOW);
    digitalWrite(LED_BACKWARD_PIN, LOW);
    analogWrite(LED_PWM_PIN, 0);
}

void motor_driver_apply(void) {
    int power = motor_get_power();
    int dir   = motor_get_direction();

    if (power == 0 || dir == 0) {
        digitalWrite(LED_FORWARD_PIN, LOW);
        digitalWrite(LED_BACKWARD_PIN, LOW);
        analogWrite(LED_PWM_PIN, 0);
        return;
    }

    if (dir > 0) {
        digitalWrite(LED_FORWARD_PIN, HIGH);
        digitalWrite(LED_BACKWARD_PIN, LOW);
    } else {
        digitalWrite(LED_FORWARD_PIN, LOW);
        digitalWrite(LED_BACKWARD_PIN, HIGH);
    }

    analogWrite(LED_PWM_PIN, map_power_to_pwm(power));
}
