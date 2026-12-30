#include "UGV.h"

float gyroBiasX = 0, gyroBiasY = 0, gyroBiasZ = 0;

IMU myIMUData;

void vIMU_Task(void *pvParameters) {
    (void)pvParameters;

    const float inv_16384_0 = 1.0f / 16384.0f;
    const TickType_t Period = pdMS_TO_TICKS(5);
    TickType_t LastWakeTime = xTaskGetTickCount();

    const uint8_t reg_addr = ICM20948_00_ACCEL_XOUT_H | 0x80;
    uint8_t raw_data[13];

    while(1) {
        xTaskDelayUntil(&LastWakeTime, Period);

        memset(raw_data, 0xFF, 13);
        __DSB(); __ISB();
        raw_data[0] = reg_addr;

        IMU_CS_LOW();
        IMU_Transfer_Buffer(raw_data, 13);
        IMU_CS_HIGH();

        myIMUData.accel.X = (int16_t)((raw_data[1] << 8) | raw_data[2]);   // Accel X
        myIMUData.accel.Y = (int16_t)((raw_data[3] << 8) | raw_data[4]);   // Accel Y
        myIMUData.accel.Z = (int16_t)((raw_data[5] << 8) | raw_data[6]);   // Accel Z
    
        myIMUData.gyro.X  = ( (int16_t)((raw_data[7] << 8) | raw_data[8]) - gyroBiasX ) * inv_16384_0;   // Gyro X
        myIMUData.gyro.Y  = ( (int16_t)((raw_data[9] << 8) | raw_data[10]) - gyroBiasY ) * inv_16384_0;   // Gyro Y
        myIMUData.gyro.Z  = ( (int16_t)((raw_data[11] << 8) | raw_data[12]) - gyroBiasZ ) * inv_16384_0; // Gyro Z
    }
}

void vGPS_Task(void *pvParameters) {
    (void)pvParameters;

    uint8_t b;
    ubx_status_t state;
    ubx_nav_pvt_t ubx_nav_pvt = {0};
    ubx_general_reset(&ubx_nav_pvt.ubx_general);

    while(1) {
        GPS_Read(&b, 1);
        state = ubx_nav_pvt_addByte(&ubx_nav_pvt, b);
        if(state == UBX_MSG_SUCCESS) {
            //ubx_nav_pvt came and ready to process
        } else if(state == UBX_MSG_FAILED) {

        }
    }
}

void vMotor_Controller_Task(void *pvParameters) {
    (void)pvParameters;

    while(1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}