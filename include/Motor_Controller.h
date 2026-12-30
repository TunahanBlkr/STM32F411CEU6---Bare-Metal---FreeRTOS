#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "USART.h"
#include "MCP4725.h"
#include "VOTOL_Protocol.h"
#include "PID.h"

int8_t Motor_Initialize(void);

#ifdef __cplusplus
}
#endif

#endif