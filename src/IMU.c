#include "IMU.h"

void IMU_Write_Reg(uint8_t reg, uint8_t value) {
    IMU_CS_LOW();
    IMU_Transfer_Blocking(reg);
    IMU_Transfer_Blocking(value);
    IMU_CS_HIGH();
}

uint8_t IMU_Read_Reg(uint8_t reg) {
    IMU_CS_LOW();
    IMU_Transfer_Blocking(reg | 0x80);
    uint8_t receive = IMU_Receive_Blocking();
    IMU_CS_HIGH();
    return receive;
}

void IMU_Bank_Select(uint8_t bank) {
    if(bank>3) return;
    IMU_Write_Reg(0x7F, (bank << 4));
}

int8_t IMU_Initialize(void) {
    IMU_Init(750000, SPI_MSB_First, CPOL_HIGH_CPHA_HIGH);

    int Attempt_Counter = 100;
    uint8_t id = 0xFF;
    while(Attempt_Counter--) {
        IMU_Bank_Select(0);
        id = IMU_Read_Reg(0x00);
        if (id == 0xEA) break;
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    if(id != 0xEA) {
        return -1;
    }

    IMU_Bank_Select(0);

    IMU_Write_Reg(ICM20948_00_PWR_MGMT_1, 0x80); // ICM-20948 Reset
    vTaskDelay(pdMS_TO_TICKS(10));
    IMU_Write_Reg(ICM20948_00_PWR_MGMT_1, 0x01); // ICM-20948 Wake-Up
    vTaskDelay(pdMS_TO_TICKS(10));

    IMU_Bank_Select(2);
    
    IMU_Write_Reg(ICM20948_02_GYRO_SMPLRT_DIV, 0x05); // GYRO_DIV -> 200Hz
    IMU_Write_Reg(ICM20948_02_GYRO_CONFIG_1, 0x0F); // 2000 DPS, DLPF Active
    IMU_Write_Reg(ICM20948_02_ACCEL_SMPLRT_DIV_MSB, 0x00); // ACCEL_DIV MSB
    IMU_Write_Reg(ICM20948_02_ACCEL_SMPLRT_DIV_LSB, 0x04); // ACCEL_DIV LSB -> 200Hz
    IMU_Write_Reg(ICM20948_02_ACCEL_CONFIG, 0x09); // 2g, DLPF Active

    IMU_Bank_Select(0);

    IMU_Change_Speed(3000000);

    return 0;
}