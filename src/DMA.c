#include "DMA.h"

void DMA_StreamX_Init_For_Communication_Protocols(DMA_Init_Struct DMA_Init) {
    if(((uint32_t) (DMA_Init.DMA_Stream)) < DMA2_BASE) {
        if(DMA_Init.direction == MEM_TO_MEM) return;
        RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN_Msk;
        __DSB(); __ISB();
    }
    else {
        RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN_Msk;
        __DSB(); __ISB();
    }

    DMA_Init.DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (DMA_Init.DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    DMA_Init.DMA_Stream->CR = DMA_SxCR_CHSEL_SET(DMA_Init.channel) | DMA_SxCR_PL_SET(DMA_Init.pl_level) | DMA_SxCR_DIR_SET(DMA_Init.direction) | DMA_SxCR_MINC_Msk;

    DMA_Init.DMA_Stream->NDTR = DMA_Init.DMA_NDTR;
    DMA_Init.DMA_Stream->PAR  = DMA_Init.PER_BASE_ADDR; // DR_REGISTER_ADDR
    DMA_Init.DMA_Stream->M0AR = DMA_Init.MEM_BASE_ADDR; // BUFFER_ADDR

    DMA_StreamX_Clear_Flags(DMA_Init.DMA_Stream);
}

bool DMA_StreamX_Ready_For_Communication_Protocols(DMA_Stream_TypeDef* DMA_Stream) {
    if(DMA_Stream->CR & DMA_SxCR_EN_Msk) return false; // DMA still working
    if(DMA_Stream->CR & DMA_SxCR_MINC_Msk) return true; // DMA Ready
    return false; // DMA is not configurated
}

void DMA_StreamX_Clear_Flags(DMA_Stream_TypeDef* DMA_Stream) {
         if(DMA_Stream == DMA1_Stream0) DMA1->LIFCR = 0x3D << 0;
    else if(DMA_Stream == DMA1_Stream1) DMA1->LIFCR = 0x3D << 6;
    else if(DMA_Stream == DMA1_Stream2) DMA1->LIFCR = 0x3D << 16;
    else if(DMA_Stream == DMA1_Stream3) DMA1->LIFCR = 0x3D << 22;
    else if(DMA_Stream == DMA1_Stream4) DMA1->HIFCR = 0x3D << 0;
    else if(DMA_Stream == DMA1_Stream5) DMA1->HIFCR = 0x3D << 6;
    else if(DMA_Stream == DMA1_Stream6) DMA1->HIFCR = 0x3D << 16;
    else if(DMA_Stream == DMA1_Stream7) DMA1->HIFCR = 0x3D << 22;
    else if(DMA_Stream == DMA2_Stream0) DMA2->LIFCR = 0x3D << 0;
    else if(DMA_Stream == DMA2_Stream1) DMA2->LIFCR = 0x3D << 6;
    else if(DMA_Stream == DMA2_Stream2) DMA2->LIFCR = 0x3D << 16;
    else if(DMA_Stream == DMA2_Stream3) DMA2->LIFCR = 0x3D << 22;
    else if(DMA_Stream == DMA2_Stream4) DMA2->HIFCR = 0x3D << 0;
    else if(DMA_Stream == DMA2_Stream5) DMA2->HIFCR = 0x3D << 6;
    else if(DMA_Stream == DMA2_Stream6) DMA2->HIFCR = 0x3D << 16;
    else if(DMA_Stream == DMA2_Stream7) DMA2->HIFCR = 0x3D << 22;
}

void DMA_StreamX_Start(DMA_Stream_TypeDef* DMA_Stream, uint16_t size) {
    DMA_StreamX_Clear_Flags(DMA_Stream);
    DMA_Stream->NDTR = size;
    DMA_Stream->CR |= DMA_SxCR_EN_Msk;
}