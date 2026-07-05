#ifndef USART_H
#define USART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h"
#include "FreeRTOS.h"
#include "stream_buffer.h"
#include "semphr.h"
#include "DMA.h"

#ifndef APB1_CLK_FREQ
#define APB1_CLK_FREQ 48000000U
#endif

#ifndef APB2_CLK_FREQ
#define APB2_CLK_FREQ 96000000U
#endif

#define USART_BUFFER_SIZE 256
#define TRIGGER_LEVEL 1

#define USART1_TX_DMA_Stream     DMA2_Stream7
#define USART1_TX_DMA_Channel    4
#define USART1_RX_DMA_Stream     DMA2_Stream5
#define USART1_RX_DMA_Channel    4

#define USART2_TX_DMA_Stream     DMA1_Stream6
#define USART2_TX_DMA_Channel    4
#define USART2_RX_DMA_Stream     DMA1_Stream5
#define USART2_RX_DMA_Channel    4

#define USART6_TX_DMA_Stream     DMA2_Stream6
#define USART6_TX_DMA_Channel    5
#define USART6_RX_DMA_Stream     DMA2_Stream1
#define USART6_RX_DMA_Channel    5

void USART1_Init(uint32_t baudrate);
void USART1_Read(char* s, uint16_t size);
int16_t USART1_Write(char* s, uint16_t size);

void USART2_Init(uint32_t baudrate);
void USART2_Read(char* s, uint16_t size);
int16_t USART2_Write(char* s, uint16_t size);

void USART6_Init(uint32_t baudrate);
void USART6_Read(char* s, uint16_t size);
int16_t USART6_Write(char* s, uint16_t size);

#ifdef __cplusplus
}
#endif

#endif