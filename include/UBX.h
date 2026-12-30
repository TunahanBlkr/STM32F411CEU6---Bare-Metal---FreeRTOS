#ifndef UBX_H
#define UBX_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/* UBX-General Functions ******************************************************/
/******************************************************************************/

#define UBX_PREAMBLE_1        0xB5
#define UBX_PREAMBLE_2        0x62

typedef enum { UBX_MSG_FAILED, UBX_MSG_SUCCESS, UBX_MSG_WAITING } ubx_status_t;

typedef struct {
    bool preamble_1_received;
    bool preamble_2_received;
    uint8_t  buffer[256];
    uint16_t pos;
    uint32_t payload_length;
} ubx_general_t;

void ubx_general_reset(ubx_general_t* ubx_general);
ubx_status_t ubx_addByte(ubx_general_t* ubx_general, uint8_t b);
ubx_status_t ubx_addByteSpecific(ubx_general_t* ubx_general, uint8_t b, uint8_t msg_class, uint8_t msg_id);

uint16_t ubx_msg_generate(uint8_t* ubx_msg, const uint8_t* payload, uint16_t len, uint8_t msg_class, uint8_t msg_id);

/******************************************************************************/
/* UBX-NAV Functions **********************************************************/
/******************************************************************************/

#define UBX_NAV_CLASS     0x01
#define UBX_NAV_PVT_ID    0x07

typedef struct {
    uint32_t iTOW;              /* GPS zamanı (ms) */
    uint8_t  fixType;           /* 0: no fix, 2: 2D, 3: 3D */
    bool     gnssFixOK;         /* Gecerli fix bayragi */
    uint8_t  numSV;             /* Kullanilan uydu sayisi */
    double   lon_deg;           /* Boylam (derece) */
    double   lat_deg;           /* Enlem (derece) */
    double   height_m;          /* Elipsoid yuksekligi (m) */
    double   hMSL_m;            /* Deniz seviyesi ustu yukseklik (m) */
    float    hAcc_m;            /* Yatay dogruluk (m) */
    float    vAcc_m;            /* Dikey dogruluk (m) */
    float    velN_mps;          /* Kuzey hizi (m/s) */
    float    velE_mps;          /* Dogu hizi (m/s) */
    float    velD_mps;          /* Asagi hizi (m/s) */
    float    sAcc_mps;          /* Hiz dogrulugu (m/s) */
    ubx_general_t ubx_general;
} ubx_nav_pvt_t;

ubx_status_t ubx_nav_pvt_addByte(ubx_nav_pvt_t* ubx_nav_pvt, uint8_t b);
void ubx_nav_pvt_parser(ubx_nav_pvt_t* ubx_nav_pvt);

/******************************************************************************/
/* UBX-CFG Functions **********************************************************/
/******************************************************************************/

#define UBX_CFG_CLASS     0x06
#define UBX_CFG_PRT_ID    0x00
#define UBX_CFG_MSG_ID    0x01

uint16_t ubx_cfg_prt_msg_generate(uint8_t* ubx_msg, uint32_t baudrate);
uint16_t ubx_cfg_msg_msg_generate(uint8_t* ubx_msg, uint8_t msg_class, uint8_t msg_id, uint8_t rate);

/******************************************************************************/
/* UBX-MON Functions **********************************************************/
/******************************************************************************/

#define UBX_MON_CLASS     0x0A
#define UBX_MON_VER_ID    0x04

ubx_status_t ubx_mon_ver_addByte(ubx_general_t* ubx_general, uint8_t b);
uint16_t ubx_mon_ver_msg_generate(uint8_t* ubx_msg);

/******************************************************************************/
/* UBX-ACK Functions **********************************************************/
/******************************************************************************/

#define UBX_ACK_CLASS    0x05
#define UBX_ACK_ACK_ID   0x01
#define UBX_ACK_NACK_ID   0x00

ubx_status_t ubx_ack_addByte(ubx_general_t* ubx_general, uint8_t b);
bool ubx_ack_checker(ubx_general_t* ubx_general, uint8_t msg_class, uint8_t msg_id);
bool ubx_nack_checker(ubx_general_t* ubx_general, uint8_t msg_class, uint8_t msg_id);

#ifdef __cplusplus
}
#endif

#endif