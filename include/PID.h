#ifndef PID_H
#define PID_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    bool  FirstTime;

    float *Input; float *Output; float *SetPoint;

    float kp; float ki; float kd;

    float Integral;
    float LastMeasured;

    float MinLimit;
    float MaxLimit;
} PID;

void PID_Init(PID *pid, float *input, float *output, float *setpoint, float kp, float ki, float kd, float min, float max);
void PID_Compute(PID *pid, uint32_t dt_in_ms);
void PID_Reset(PID *pid);
void PID_SetGains(PID *pid, float kp, float ki, float kd);

#ifdef __cplusplus
}
#endif

#endif