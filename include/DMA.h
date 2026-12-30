#ifndef DMA_H
#define DMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h"

#define DMA_SxCR_CHSEL_SET(x)     (((x) & 0x7) << DMA_SxCR_CHSEL_Pos)
#define DMA_SxCR_PL_SET(x)        (((x) & 0x3) << DMA_SxCR_PL_Pos)
#define DMA_SxCR_DIR_SET(x)       (((x) & 0x3) << DMA_SxCR_DIR_Pos)

typedef enum { PL_LOW, PL_MEDIUM, PL_HIGH, PL_VERY_HIGH} DMA_PRIORITY_LEVEL;
typedef enum { PER_TO_MEM, MEM_TO_PER, MEM_TO_MEM} DMA_DIRECTION;

#ifdef __cplusplus
}
#endif

#endif