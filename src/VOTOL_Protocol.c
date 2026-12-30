#include "VOTOL_Protocol.h"

/******************************************************************************/
/* VOTOL-Static Functions ****************************************************/
/******************************************************************************/

static uint32_t read_u32_be(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | ((uint32_t)p[3] << 0)  ;
}

static uint16_t read_u16_be(const uint8_t* p) {
    return ((uint16_t)p[0] << 8) | ((uint16_t)p[1] << 0);
}

static uint8_t xor_checksum(uint8_t* _buffer, uint8_t size) {
    uint8_t xor_sum = 0;

    for(int i=0; i<size; i++) {
        xor_sum ^= _buffer[i]; 
    }

    return xor_sum;
}

static void Votol_General_Reset(votol_general_t* votol_general) {
    if(!votol_general) return;

    votol_general->preamble_1_received = false;
    votol_general->preamble_2_received = false;
    votol_general->pos = 0;
}

static votol_status_t Votol_General_addByte(votol_general_t* votol_general, uint8_t b) {
    if(!votol_general) return VOTOL_MSG_FAILED;

    if(!votol_general->preamble_1_received) {
        if(b == VOTOL_PREAMBLE_FOR_RECEIVE_1) {
            votol_general->preamble_1_received = true;
        } else {
            return VOTOL_MSG_WAITING;
        }
    } else if(!votol_general->preamble_2_received) {
        if(b == VOTOL_PREAMBLE_FOR_RECEIVE_2) {
            votol_general->preamble_2_received = true;
        } else if(b == VOTOL_PREAMBLE_FOR_RECEIVE_1) {
            return VOTOL_MSG_WAITING;
        } else {
            Votol_General_Reset(votol_general);
            return VOTOL_MSG_FAILED;
        }
    }

    votol_general->buffer[votol_general->pos++] = b;

    if(votol_general->pos == 24) {
        if(b != '\r') {
            Votol_General_Reset(votol_general);
            return VOTOL_MSG_FAILED;
        } else {
            uint8_t checksum = xor_checksum(votol_general->buffer, 22);

            if(checksum == votol_general->buffer[22]) return VOTOL_MSG_SUCCESS;

            Votol_General_Reset(votol_general);
            return VOTOL_MSG_FAILED;
        }
    }

    return VOTOL_MSG_WAITING;
}

/******************************************************************************/
/* VOTOL SHOW Functions *******************************************************/
/******************************************************************************/

static int8_t Votol_Show_Parse(VOTOL_EM100_Show_Typedef* Votol_EM100);

void Votol_Show_Reset(VOTOL_EM100_Show_Typedef* Votol_EM100) {
    if(!Votol_EM100) return;

    Votol_General_Reset(&Votol_EM100->votol_general);

    Votol_EM100->Batery_Voltage = 0.0f;
    Votol_EM100->Batery_Current = 0.0f;

    Votol_EM100->Fault_Code = 0;
    Votol_EM100->RPM        = 0;

    Votol_EM100->Inside_Tempature  = 0;
    Votol_EM100->Outside_Tempature = 0;

    Votol_EM100->Tempature_Coefficient = 0;

    Votol_EM100->Status_Flag      = 0;
    Votol_EM100->Controller_State = 0;
}

votol_status_t Votol_Show_addByte(VOTOL_EM100_Show_Typedef* Votol_EM100, uint8_t b) {
    if(!Votol_EM100) return VOTOL_MSG_FAILED;

    votol_status_t state = Votol_General_addByte(&Votol_EM100->votol_general, b);

    if(state == VOTOL_MSG_SUCCESS) Votol_Show_Parse(Votol_EM100);

    return state;
}

int8_t Votol_Show_Create_Msg(uint8_t* votol_msg) {
    if(!votol_msg) return -1;

    // Either this: c9 14 02 53 48 4f 57 00 00 00 00 00 aa 00 00 00 1e aa 04 67 00 f3 52 0d
    // Or this:     c9 14 02 53 48 4f 57 00 00 00 00 00 aa 00 00 00 18 aa 00 00 00 00 c4 0d

    votol_msg[0]  = VOTOL_PREAMBLE_FOR_SEND_1; // 0xc9
    votol_msg[1]  = VOTOL_PREAMBLE_FOR_SEND_2; // 0x14
    votol_msg[2]  = 0x02;
    votol_msg[3]  = 0x53;                      // 'S'
    votol_msg[4]  = 0x48;                      // 'H'
    votol_msg[5]  = 0x4F;                      // 'O'
    votol_msg[6]  = 0x57;                      // 'W'
    votol_msg[7]  = 0x00;
    votol_msg[8]  = 0x00;
    votol_msg[9]  = 0x00;
    votol_msg[10] = 0x00;
    votol_msg[11] = 0x00;
    votol_msg[12] = 0xAA;
    votol_msg[13] = 0x00;
    votol_msg[14] = 0x00;
    votol_msg[15] = 0x00;
    votol_msg[16] = 0x1E;                      // OR 0x18
    votol_msg[17] = 0xAA;
    votol_msg[18] = 0x04;                      // OR 0x00
    votol_msg[19] = 0x67;                      // OR 0x00
    votol_msg[20] = 0x00;
    votol_msg[21] = 0xF3;                      // OR 0x00
    votol_msg[22] = 0x52;                      // OR 0xC4
    votol_msg[23] = 0x0D;                      // '\r'

    return 0;
}

static int8_t Votol_Show_Parse(VOTOL_EM100_Show_Typedef* Votol_EM100) {
    if(!Votol_EM100) return -1;

    uint8_t* data = Votol_EM100->votol_general.buffer;

    Votol_EM100->Batery_Voltage = (float) read_u16_be(&data[5]) / 10.0f;
    Votol_EM100->Batery_Current = (float) read_u16_be(&data[7]) / 10.0f;

    Votol_EM100->Fault_Code = read_u32_be(&data[10]);
    Votol_EM100->RPM        = read_u16_be(&data[14]);

    Votol_EM100->Inside_Tempature  = (int16_t)data[16] - 50;
    Votol_EM100->Outside_Tempature = (int16_t)data[17] - 50;

    Votol_EM100->Tempature_Coefficient = read_u16_be(&data[18]);

    Votol_EM100->Status_Flag      = data[20];
    Votol_EM100->Controller_State = data[21];

    Votol_General_Reset(&Votol_EM100->votol_general);

    return 0;
}