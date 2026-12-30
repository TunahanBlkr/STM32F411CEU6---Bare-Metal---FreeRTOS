#include "GPS.h"

int8_t Check_GPS_Connection(void) {
    ubx_general_t ubx_msg;
    uint8_t ubx_mon_ver[16] = {0};

    ubx_general_reset(&ubx_msg);
    uint16_t msg_size = ubx_mon_ver_msg_generate(ubx_mon_ver);
    if(msg_size == 0) return -4;

    if(GPS_Clear_Buffer() != 0) return -3;
    if(GPS_Write(ubx_mon_ver, msg_size) != msg_size) return -2;

    uint8_t b;
    ubx_status_t state;

    while(1) {
        GPS_Read(&b, 1);
        state = ubx_mon_ver_addByte(&ubx_msg, b);
        if(state == UBX_MSG_SUCCESS) {
            ubx_general_reset(&ubx_msg);
            return 0;
        }
        if(state == UBX_MSG_FAILED) {
            ubx_general_reset(&ubx_msg);
        }
    }
}

int8_t GPS_Initialize(void) {
    GPS_Init(GPS_BaudRate);

    int8_t cf = Check_GPS_Connection();
    if(cf != 0) return cf;
    
    uint8_t b;
    ubx_status_t state;
    ubx_general_t ubx_msg;
    uint8_t ubx_tx_buffer[256] = {0};

    ubx_general_reset(&ubx_msg);
    uint16_t msg_size = ubx_cfg_prt_msg_generate(ubx_tx_buffer, GPS_BaudRate);
    if(msg_size == 0) return -4;

    if(GPS_Clear_Buffer() != 0) return -3;
    if(GPS_Write(ubx_tx_buffer, msg_size) != msg_size) return -2;

    while(1) {
        GPS_Read(&b, 1);
        state = ubx_ack_addByte(&ubx_msg, b);
        if(state == UBX_MSG_SUCCESS) {
            if(ubx_ack_checker(&ubx_msg, UBX_CFG_CLASS, UBX_CFG_PRT_ID)) break;
            if(ubx_nack_checker(&ubx_msg, UBX_CFG_CLASS, UBX_CFG_PRT_ID)) return -1;
            ubx_general_reset(&ubx_msg);
        }
        if(state == UBX_MSG_FAILED) {
            ubx_general_reset(&ubx_msg);
        }
    }

    ubx_general_reset(&ubx_msg);
    msg_size = ubx_cfg_msg_msg_generate(ubx_tx_buffer, UBX_NAV_CLASS, UBX_NAV_PVT_ID , 1);
    if(msg_size == 0) return -4;

    if(GPS_Clear_Buffer() != 0) return -3;
    if(GPS_Write(ubx_tx_buffer, msg_size) != msg_size) return -2;

    while(1) {
        GPS_Read(&b, 1);
        state = ubx_ack_addByte(&ubx_msg, b);
        if(state == UBX_MSG_SUCCESS) {
            if(ubx_ack_checker(&ubx_msg, UBX_CFG_CLASS, UBX_CFG_MSG_ID)) break;
            if(ubx_nack_checker(&ubx_msg, UBX_CFG_CLASS, UBX_CFG_MSG_ID)) return -1;
            ubx_general_reset(&ubx_msg);
        }
        if(state == UBX_MSG_FAILED) {
            ubx_general_reset(&ubx_msg);
        }
    }

    if(GPS_Clear_Buffer() != 0) return -3;
    return 0;
}