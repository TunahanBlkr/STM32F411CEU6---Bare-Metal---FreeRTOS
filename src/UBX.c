#include "UBX.h"
#include "stddef.h"

/***********************************************************************************************************************************/
/* UBX-General Functions ***********************************************************************************************************/
/***********************************************************************************************************************************/

static uint32_t read_u32_le(const uint8_t* p) {
    return ((uint32_t)p[0]) |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static int32_t read_i32_le(const uint8_t* p) {
    return (int32_t)read_u32_le(p);
}

static uint16_t fletcher_8_bit(const uint8_t* buffer, const uint32_t len) {
    uint8_t ck_a = 0;
    uint8_t ck_b = 0;

    for(uint32_t i=0; i<len; i++) {
        ck_a = ck_a + buffer[i];
        ck_b = ck_b + ck_a;
    }

    return ( ((uint16_t) ck_a << 8) | ((uint16_t) ck_b) );
}

void ubx_general_reset(ubx_general_t* ubx_general) {
    if(!ubx_general) return;

    ubx_general->preamble_1_received = false;
    ubx_general->preamble_2_received = false;
    ubx_general->pos = 0;
    ubx_general->payload_length = 0;
}

ubx_status_t ubx_addByte(ubx_general_t* ubx_general, uint8_t b) {
    if(!ubx_general) return UBX_MSG_FAILED;

    if(!ubx_general->preamble_1_received) {
        if(b == UBX_PREAMBLE_1) {
            ubx_general->preamble_1_received = true;
        } else {
            return UBX_MSG_WAITING;
        }
    } else if (!ubx_general->preamble_2_received) {
        if (b == UBX_PREAMBLE_2) {
            ubx_general->preamble_2_received = true;
        } else if (b == UBX_PREAMBLE_1) {
            return UBX_MSG_WAITING;
        } else {
            ubx_general_reset(ubx_general);
            return UBX_MSG_FAILED;
        }
    }

    ubx_general->buffer[ubx_general->pos++] = b;

    if(ubx_general->pos == 6) {
        ubx_general->payload_length = ( (uint32_t) ubx_general->buffer[5] << 8) | ( (uint32_t) ubx_general->buffer[4] );

        if((ubx_general->payload_length + 8) > sizeof(ubx_general->buffer)) {
            ubx_general_reset(ubx_general);
            return UBX_MSG_FAILED;
        }
    }

    if(ubx_general->pos == ubx_general->payload_length + 8) {
        uint8_t* crc_buffer = &ubx_general->buffer[ubx_general->payload_length + 6];
        uint16_t actual_crc = ( (uint16_t) crc_buffer[0] << 8) | ( (uint16_t) crc_buffer[1] );
        uint16_t expected_crc = fletcher_8_bit(ubx_general->buffer + 2, ubx_general->payload_length + 4);

        if(actual_crc == expected_crc) {
            return UBX_MSG_SUCCESS;
        } else {
            ubx_general_reset(ubx_general);
            return UBX_MSG_FAILED;
        }
    }

    return UBX_MSG_WAITING;
}

ubx_status_t ubx_addByteSpecific(ubx_general_t* ubx_general, uint8_t b, uint8_t msg_class, uint8_t msg_id) {
    if(!ubx_general) return UBX_MSG_FAILED;

    ubx_status_t state = ubx_addByte(ubx_general, b);

    if(ubx_general->pos == 4){
        if((ubx_general->buffer[2] != msg_class) || (ubx_general->buffer[3] != msg_id)) {
            ubx_general_reset(ubx_general);
            return UBX_MSG_FAILED;
        }
    }

    return state;
}

uint16_t ubx_msg_generate(uint8_t* ubx_msg, const uint8_t* payload, uint16_t len, uint8_t msg_class, uint8_t msg_id) {
    if(!ubx_msg || (len > 0 && !payload)) return 0;
    
    ubx_msg[0] = UBX_PREAMBLE_1;
    ubx_msg[1] = UBX_PREAMBLE_2;
    ubx_msg[2] = msg_class;
    ubx_msg[3] = msg_id;
    ubx_msg[4] = (uint8_t)(len >> 0) & 0xFF;
    ubx_msg[5] = (uint8_t)(len >> 8) & 0xFF;

    for(uint16_t i = 0; i < len; i++) {
        ubx_msg[6+i] = payload[i];
    }

    uint16_t crc = fletcher_8_bit(ubx_msg + 2, len + 4);

    ubx_msg[len+6] = (uint8_t)(crc >> 8) & 0xFF;
    ubx_msg[len+7] = (uint8_t)(crc >> 0) & 0xFF;

    return len+8;
}

/***********************************************************************************************************************************/
/* UBX-NAV-PVT Functions ***********************************************************************************************************/
/***********************************************************************************************************************************/

ubx_status_t ubx_nav_pvt_addByte(ubx_nav_pvt_t* ubx_nav_pvt, uint8_t b) {
    if(!ubx_nav_pvt) return UBX_MSG_FAILED;

    ubx_status_t state = ubx_addByteSpecific(&ubx_nav_pvt->ubx_general, b, UBX_NAV_CLASS, UBX_NAV_PVT_ID);

    if(state == UBX_MSG_SUCCESS) {
        if(ubx_nav_pvt->ubx_general.payload_length < 72) {
            ubx_general_reset(&ubx_nav_pvt->ubx_general);
            return UBX_MSG_FAILED;
        }

        ubx_nav_pvt_parser(ubx_nav_pvt);
        ubx_general_reset(&ubx_nav_pvt->ubx_general);
        return UBX_MSG_SUCCESS;
    }

    return state;
}

void ubx_nav_pvt_parser(ubx_nav_pvt_t* ubx_nav_pvt) {
    if(!ubx_nav_pvt) return;

    uint8_t* payload = &ubx_nav_pvt->ubx_general.buffer[6];

    ubx_nav_pvt->iTOW       = read_u32_le(payload);
    ubx_nav_pvt->fixType    = payload[20];
    ubx_nav_pvt->gnssFixOK  = (payload[21] & 0x01U) != 0U;
    ubx_nav_pvt->numSV      = payload[23];

    // lon, lat: 1e-7 degree; height, hMSL: mm
    ubx_nav_pvt->lon_deg    = (double)read_i32_le(payload + 24) * 1e-7;
    ubx_nav_pvt->lat_deg    = (double)read_i32_le(payload + 28) * 1e-7;
    ubx_nav_pvt->height_m   = (double)read_i32_le(payload + 32) * 1e-3;
    ubx_nav_pvt->hMSL_m     = (double)read_i32_le(payload + 36) * 1e-3;

    // hAcc, vAcc: mm
    ubx_nav_pvt->hAcc_m     = (float)read_u32_le(payload + 40) * 1e-3f;
    ubx_nav_pvt->vAcc_m     = (float)read_u32_le(payload + 44) * 1e-3f;

    // velN, velE, velD, sAcc: mm/s
    ubx_nav_pvt->velN_mps   = (float)read_i32_le(payload + 48) * 1e-3f;
    ubx_nav_pvt->velE_mps   = (float)read_i32_le(payload + 52) * 1e-3f;
    ubx_nav_pvt->velD_mps   = (float)read_i32_le(payload + 56) * 1e-3f;
    ubx_nav_pvt->sAcc_mps   = (float)read_u32_le(payload + 68) * 1e-3f;
}

/***********************************************************************************************************************************/
/* UBX-CFG Functions ***************************************************************************************************************/
/***********************************************************************************************************************************/

uint16_t ubx_cfg_prt_msg_generate(uint8_t* ubx_msg, uint32_t baudrate) {
    const uint8_t cfg_prt[] = {
        0x01,                                   //UART PORT1
        0x00,                                   //Reserved
        0x00, 0x00,                             // txReady
        0xC0, 0x08, 0x00, 0x00,                 // Mode: 8N1
        (uint8_t) ((baudrate >> 0)  & 0xFF),
        (uint8_t) ((baudrate >> 8)  & 0xFF),
        (uint8_t) ((baudrate >> 16) & 0xFF),
        (uint8_t) ((baudrate >> 24) & 0xFF),
        0x03, 0x00,                             // UBX + NMEA Input
        0x01, 0x00,                             // UBX Output Only
        0x00, 0x00,                             // flags
        0x00, 0x00                              // reserved
    };

    return ubx_msg_generate(ubx_msg, cfg_prt, sizeof(cfg_prt), UBX_CFG_CLASS, UBX_CFG_PRT_ID);
}

uint16_t ubx_cfg_msg_msg_generate(uint8_t* ubx_msg, uint8_t msg_class, uint8_t msg_id, uint8_t rate) {
    const uint8_t cfg_msg[] = {
        msg_class,
        msg_id,
        0x00,       //I2C
        rate,       //UART1
        0x00,       //UART2 or Reserved
        0x00,       //USB
        0x00,       //SPI
        0x00        //Reserved
    };

    return ubx_msg_generate(ubx_msg, cfg_msg, sizeof(cfg_msg), UBX_CFG_CLASS, UBX_CFG_MSG_ID);
}

/***********************************************************************************************************************************/
/* UBX-MON Functions ***************************************************************************************************************/
/***********************************************************************************************************************************/

ubx_status_t ubx_mon_ver_addByte(ubx_general_t* ubx_general, uint8_t b) {
    return ubx_addByteSpecific(ubx_general, b, UBX_MON_CLASS, UBX_MON_VER_ID);
}

uint16_t ubx_mon_ver_msg_generate(uint8_t* ubx_msg) {
    return ubx_msg_generate(ubx_msg, NULL, 0, UBX_MON_CLASS, UBX_MON_VER_ID);
}

/***********************************************************************************************************************************/
/* UBX-ACK Functions ***************************************************************************************************************/
/***********************************************************************************************************************************/

ubx_status_t ubx_ack_addByte(ubx_general_t* ubx_general, uint8_t b) {
    ubx_status_t state = ubx_addByte(ubx_general, b);

    if(state == UBX_MSG_SUCCESS) {
        if(ubx_general->buffer[2] != UBX_ACK_CLASS) {
            ubx_general_reset(ubx_general);
            return UBX_MSG_FAILED;
        }
    }

    return state;
}

bool ubx_ack_checker(ubx_general_t* ubx_general, uint8_t msg_class, uint8_t msg_id) {
    if(!ubx_general) return false;

    if(ubx_general->pos != 10) return false;

    if(ubx_general->buffer[2] != UBX_ACK_CLASS) return false;

    if(ubx_general->buffer[3] != UBX_ACK_ACK_ID) return false;

    if(ubx_general->buffer[6] != msg_class) return false;

    if(ubx_general->buffer[7] != msg_id) return false;

    return true;
}

bool ubx_nack_checker(ubx_general_t* ubx_general, uint8_t msg_class, uint8_t msg_id) {
    if(!ubx_general) return false;

    if(ubx_general->pos != 10) return false;

    if(ubx_general->buffer[2] != UBX_ACK_CLASS) return false;

    if(ubx_general->buffer[3] != UBX_ACK_NACK_ID) return false;

    if(ubx_general->buffer[6] != msg_class) return false;

    if(ubx_general->buffer[7] != msg_id) return false;

    return true;
}