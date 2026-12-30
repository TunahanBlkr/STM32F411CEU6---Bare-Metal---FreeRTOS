#ifndef MCP4725_H
#define MCP4725_H

#ifdef __cplusplus
extern "C" {
#endif

#include "I2C.h"

#define MCP4725_Init            I2C1_Init
#define MCP4725_beginTransfer   I2C1_beginTransfer
#define MCP4725_Write           I2C1_Write
#define MCP4725_endTransfer     I2C1_endTransfer

typedef enum {MCP4725_EEPROM_W, MCP4725_DAC_W} MCP4725_W_Type_t;

I2C_Status_t MCP4725_setVoltage(uint8_t addr, uint16_t output, MCP4725_W_Type_t write);

#ifdef __cplusplus
}
#endif

#endif