#include <math.h>
#include "PidController.h"

#define KP 1.0f
#define KI 0.3f
#define KD 0.1f

#define EPS 1.0f
#define SP_DEFAULT 50
#define OUT_MAX 255
#define OUT_MIN -255

static float integral = 0;
static float prev_error = 0;

static int SetPoint = SP_DEFAULT;
static int Output = 0;

void pid_init(void)
{
    integral = 0;
    prev_error = 0;
}

int pid_get_sp() { return SetPoint; }
int pid_get_out() { return Output; }

void pid_key(char k)
{
    switch (k) {
        case '2': if (SetPoint < 100) SetPoint++; break;
        case '8': if (SetPoint > 0)  SetPoint--; break;
        case '5': SetPoint = SP_DEFAULT; integral = 0; break;
        case '0': SetPoint = 0;          integral = 0; break;
    }
}

int pid_compute(int sp, int pv)
{
    float dt = 0.05f;
    float error = sp - pv;

    if (fabs(error) < EPS) error = 0;

    float P = KP * error;

    if (error == 0 ||
        (error > 0 && prev_error < 0) ||
        (error < 0 && prev_error > 0))
    {
        integral = 0;
    } else {
        integral += error * dt;
    }
    float I = KI * integral;

    float D = KD * ((error - prev_error) / dt);
    prev_error = error;

    float u = P + I + D;

    if (u > OUT_MAX) u = OUT_MAX;
    if (u < OUT_MIN) u = OUT_MIN;

    Output = (int)u;
    return Output;
}
