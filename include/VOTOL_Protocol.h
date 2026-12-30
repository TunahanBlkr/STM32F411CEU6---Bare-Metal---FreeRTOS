#ifndef VOTOL_PROTOCOL_H
#define VOTOL_PROTOCOL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

#define VOTOL_PREAMBLE_FOR_SEND_1 0xC9
#define VOTOL_PREAMBLE_FOR_SEND_2 0x14

#define VOTOL_PREAMBLE_FOR_RECEIVE_1 0xC0
#define VOTOL_PREAMBLE_FOR_RECEIVE_2 0x14

typedef enum { VOTOL_MSG_FAILED, VOTOL_MSG_SUCCESS, VOTOL_MSG_WAITING } votol_status_t;

typedef struct {
    bool preamble_1_received;
    bool preamble_2_received;
    uint8_t  buffer[32];
    uint16_t pos;
} votol_general_t;

typedef struct {
    votol_general_t votol_general;

    float Batery_Voltage;            // B5-B6   (ex. 0x0214 = 532 -> 532/10 = 53.2V)
    float Batery_Current;            // B7-B8   (ex. 0x000f = 15 -> 15/10 = 1.5A)
    uint32_t Fault_Code;             // B10-B13
    uint16_t RPM;                    // B14-B15 (ex. 0x02b8 = 696RPM)
    int16_t Inside_Tempature;        // B16     (ex. 0x5d = 93 -> 93-50 = 43C) 
    int16_t Outside_Tempature;       // B17     (ex. 0x4b = 75 -> 75-50 = 25C)
    uint16_t Tempature_Coefficient;  // B18-B19 (ex. 0x22d6 = 8918)

    uint8_t Status_Flag;             // B20     (ex. 0x80 = 0b1000000 -> REGEN Active)
    /*
        b0-1= 00:L, 01:M, 10:H, 11:S (Vites)
        b2  = R
        b3  = P
        b4  = BRAKE
        b5  = ANTITHEFT
        b6  = SIDE STAND
        b7  = REGEN
    */

    uint8_t Controller_State;        // B21     (ex. 03 = RUN)
    /*
        0 = IDLE
        1 = INIT
        2 = START
        3 = RUN
        4 = STOP
        5 = BRAKE
        6 = WAIT
        7 = FAULT
    */
} VOTOL_EM100_Show_Typedef;

void Votol_Show_Reset(VOTOL_EM100_Show_Typedef* Votol_EM100);
votol_status_t Votol_Show_addByte(VOTOL_EM100_Show_Typedef* Votol_EM100, uint8_t b);
int8_t Votol_Show_Create_Msg(uint8_t* votol_msg);

#ifdef __cplusplus
}
#endif

#endif