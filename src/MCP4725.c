#include "MCP4725.h"

I2C_Status_t MCP4725_setVoltage(uint8_t addr, uint16_t output, MCP4725_W_Type_t write) {
    I2C_Status_t status;

    output &= 0xFFF;

    uint8_t packet[3];

    if(write == MCP4725_EEPROM_W) {
        packet[0] = 0x60;
    } else {
        packet[0] = 0x40;
    }
    
    output = (uint16_t) ((0.68 * (float) output) + 655.2); // 0.8 - 4.2

    packet[1] = (output >> 4) & 0xFF;
    packet[2] = (output << 4) & 0xFF;

    MCP4725_beginTransfer(&status);
    MCP4725_Write(addr, packet, 3, I2C_STOP, &status);
    MCP4725_endTransfer(&status);

    return status;
}