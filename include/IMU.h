#ifndef IMU_H
#define IMU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "SPI.h"
#include "FreeRTOS.h"
#include "task.h"

#define IMU_Init               SPI2_Init
#define IMU_Change_Speed       SPI2_Change_Speed
#define IMU_CS_LOW             SPI2_CS_LOW
#define IMU_CS_HIGH            SPI2_CS_HIGH
#define IMU_Transfer_Blocking  SPI2_Transfer_Blocking
#define IMU_Receive_Blocking   SPI2_Receive_Blocking
#define IMU_Transfer_Buffer    SPI2_Transfer_Buffer
#define IMU_Receive_Buffer     SPI2_Receive_Buffer

#define ICM20948_00_PWR_MGMT_1            0x06
#define ICM20948_00_ACCEL_XOUT_H          0x2D

#define ICM20948_02_GYRO_SMPLRT_DIV       0x00
#define ICM20948_02_GYRO_CONFIG_1         0x01
#define ICM20948_02_ACCEL_SMPLRT_DIV_MSB  0x10
#define ICM20948_02_ACCEL_SMPLRT_DIV_LSB  0x11
#define ICM20948_02_ACCEL_CONFIG          0x14

typedef struct {
    int16_t X;
    int16_t Y;
    int16_t Z;
} IMU_AXIS;

typedef struct {
    IMU_AXIS accel;
    IMU_AXIS gyro;
} IMU;

void IMU_Bank_Select(uint8_t bank);
void IMU_Write_Reg(uint8_t reg, uint8_t value);
uint8_t IMU_Read_Reg(uint8_t reg);
int8_t IMU_Initialize(void);

#ifdef __cplusplus
}
#endif

#endif