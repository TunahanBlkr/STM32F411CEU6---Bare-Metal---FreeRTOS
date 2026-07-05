#ifndef DMA_H
#define DMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h"
#include <stdbool.h>

#define DMA_SxCR_CHSEL_SET(x)     (((x) & 0x7) << DMA_SxCR_CHSEL_Pos)
#define DMA_SxCR_PL_SET(x)        (((x) & 0x3) << DMA_SxCR_PL_Pos)
#define DMA_SxCR_DIR_SET(x)       (((x) & 0x3) << DMA_SxCR_DIR_Pos)

typedef enum { PL_LOW, PL_MEDIUM, PL_HIGH, PL_VERY_HIGH} DMA_PRIORITY_LEVEL;
typedef enum { PER_TO_MEM, MEM_TO_PER, MEM_TO_MEM} DMA_DIRECTION;

typedef struct {
    DMA_Stream_TypeDef* DMA_Stream;
    uint32_t channel;
    uint32_t DMA_NDTR;
    uint32_t PER_BASE_ADDR;
    uint32_t MEM_BASE_ADDR;
    DMA_PRIORITY_LEVEL pl_level;
    DMA_DIRECTION direction;
} DMA_Init_Struct;

void DMA_StreamX_Init_For_Communication_Protocols(DMA_Init_Struct DMA_Init);
bool DMA_StreamX_Ready_For_Communication_Protocols(DMA_Stream_TypeDef* DMA_Stream);
void DMA_StreamX_Clear_Flags(DMA_Stream_TypeDef* DMA_Stream);
void DMA_StreamX_Start(DMA_Stream_TypeDef* DMA_Stream, uint16_t size);

#ifdef __cplusplus
}
#endif

#endif