#ifndef UGV_H
#define UGV_H

#ifdef __cplusplus
extern "C" {
#endif

#include "IMU.h"
#include "GPS.h"
#include "Motor_Controller.h"

void vIMU_Task(void *pvParameters);
void vGPS_Task(void *pvParameters);
void vMotor_Controller_Task(void *pvParameters);

#ifdef __cplusplus
}
#endif

#endif