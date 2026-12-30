#ifndef I2C_H
#define I2C_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h"
#include "FreeRTOS.h"
#include "semphr.h"

#ifndef APB1_CLK_FREQ
#define APB1_CLK_FREQ 48000000U
#endif

typedef enum { I2C_STANDART, I2C_FAST, } I2C_Speed_Mode_t;
typedef enum { I2C_NO_STOP, I2C_STOP } I2C_Stop_Generate_t;
typedef enum { COMPLETED, NON_INITIALIZED, ZERO_SIZE_ERROR, RUNNING, BERR_ERR, ARLO_ERR, AF_ERR/*, TIMEOUT_ERR*/ } I2C_Status_t;

void I2C1_Init(I2C_Speed_Mode_t mode); // SCL1 - PB6  // SDA1 - PB7 //
void I2C2_Init(I2C_Speed_Mode_t mode); // SCL2 - PB10 // SDA2 - PB9 //
void I2C3_Init(I2C_Speed_Mode_t mode); // SCL3 - PA8  // SDA3 - PB8 //

void I2C1_beginTransfer(volatile I2C_Status_t* status_token);
void I2C2_beginTransfer(volatile I2C_Status_t* status_token);
void I2C3_beginTransfer(volatile I2C_Status_t* status_token);

void I2C1_Write(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);
void I2C2_Write(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);
void I2C3_Write(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);

void I2C1_Read(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);
void I2C2_Read(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);
void I2C3_Read(uint8_t addr, uint8_t* buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token);

void I2C1_endTransfer(volatile I2C_Status_t* status_token);
void I2C2_endTransfer(volatile I2C_Status_t* status_token);
void I2C3_endTransfer(volatile I2C_Status_t* status_token);

#ifdef __cplusplus
}
#endif

#endif