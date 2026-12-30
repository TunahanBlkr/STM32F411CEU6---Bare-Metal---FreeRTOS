#include "PID.h"
#include "math.h"

#define DT_MIN 1U
#define DT_MAX 1000U

static float clampf(float val, float lo, float hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

void PID_Init(PID *pid, float *input, float *output, float *setpoint, float kp, float ki, float kd, float min, float max) {
    pid->FirstTime = true;

    pid->Input = input;
    pid->Output = output;
    pid->SetPoint = setpoint;
    
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;

    pid->Integral = 0.0f;
    pid->LastMeasured = 0.0f;
    
    pid->MinLimit = min;
    pid->MaxLimit = max;
}

void PID_Compute(PID *pid, uint32_t dt_in_ms) {
    if (dt_in_ms < DT_MIN || dt_in_ms > DT_MAX)
        dt_in_ms = 1U;

    float dt_in_s = ((float) dt_in_ms) / 1000.0f;

    if (!isfinite(*pid->SetPoint)) *pid->SetPoint = 0.0f;
    if (!isfinite(*pid->Input)) *pid->Input = 0.0f;

    float error = *pid->SetPoint - *pid->Input;

    float p = pid->kp * error;

    pid->Integral += error * dt_in_s;
    pid->Integral = clampf(pid->Integral, pid->MinLimit, pid->MaxLimit);
    float i = pid->ki * pid->Integral;

    float d = 0.0f;
    if (!pid->FirstTime && (pid->kd != 0.0f)) {
        float d_measured = (*pid->Input - pid->LastMeasured) / dt_in_s;
        d = -pid->kd * d_measured;
    }

    pid->FirstTime = false;
    pid->LastMeasured = *pid->Input;

    float output = p + i + d;
    float clamped = clampf(output, pid->MinLimit, pid->MaxLimit);

    if (output != clamped) {
        pid->Integral -= error * dt_in_s;
    }

    *pid->Output = clamped;
}

void PID_Reset(PID *pid) {
    pid->FirstTime = true;
    pid->Integral = 0.0f;
    pid->LastMeasured = 0.0f;
}

void PID_SetGains(PID *pid, float kp, float ki, float kd) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
}