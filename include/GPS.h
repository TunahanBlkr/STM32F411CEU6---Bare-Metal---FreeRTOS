#ifndef GPS_H
#define GPS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "USART.h"
#include "UBX.h"

#define GPS_Init            USART2_Init
#define GPS_ChangeBaudRate  USART2_ChangeBaudRate
#define GPS_Clear_Buffer    USART2_Flush
#define GPS_Read            USART2_Read
#define GPS_Write           USART2_Write

#define GPS_BaudRate        115200

int8_t Check_GPS_Connection(void);
int8_t GPS_Initialize(void);

#ifdef __cplusplus
}
#endif

#endif