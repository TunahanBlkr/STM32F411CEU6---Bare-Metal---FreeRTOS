#ifndef SPI_H
#define SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "DMA.h"
#include <string.h>

#ifndef APB1_CLK_FREQ
#define APB1_CLK_FREQ 48000000U
#endif

#ifndef APB2_CLK_FREQ
#define APB2_CLK_FREQ 96000000U
#endif

#define SPI_BUFFER_SIZE 32

#define SPI1_TX_DMA_Stream     DMA2_Stream3
#define SPI1_TX_DMA_Channel    3
#define SPI1_RX_DMA_Stream     DMA2_Stream2
#define SPI1_RX_DMA_Channel    3

#define SPI2_TX_DMA_Stream     DMA1_Stream4
#define SPI2_TX_DMA_Channel    0
#define SPI2_RX_DMA_Stream     DMA1_Stream3
#define SPI2_RX_DMA_Channel    0

#define SPI3_TX_DMA_Stream     DMA1_Stream7
#define SPI3_TX_DMA_Channel    0
#define SPI3_RX_DMA_Stream     DMA1_Stream2
#define SPI3_RX_DMA_Channel    0

typedef enum {SPI_MSB_First, SPI_LSB_First} SPI_BitOrder;
typedef enum {CPOL_LOW_CPHA_LOW, CPOL_LOW_CPHA_HIGH, CPOL_HIGH_CPHA_LOW, CPOL_HIGH_CPHA_HIGH} SPI_CPOL_CPHA;

/******************************************************************/
/* SPI Initialization *********************************************/
/******************************************************************/

void SPI1_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha);
void SPI2_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha);
void SPI3_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha);

/******************************************************************/
/* SPI Transfer Blocking Functions ********************************/
/******************************************************************/

uint16_t SPI1_Transfer_Blocking(uint16_t c);
uint16_t SPI2_Transfer_Blocking(uint16_t c);
uint16_t SPI3_Transfer_Blocking(uint16_t c);
uint16_t SPI1_Receive_Blocking(void);
uint16_t SPI2_Receive_Blocking(void);
uint16_t SPI3_Receive_Blocking(void);

/******************************************************************/
/* SPI Transfer Buffer Functions **********************************/
/******************************************************************/

int16_t SPI1_Transfer_Buffer(uint8_t* buffer, uint16_t size);
int16_t SPI2_Transfer_Buffer(uint8_t* buffer, uint16_t size);
int16_t SPI3_Transfer_Buffer(uint8_t* buffer, uint16_t size);
int16_t SPI1_Receive_Buffer(uint8_t* buffer, uint16_t size);
int16_t SPI2_Receive_Buffer(uint8_t* buffer, uint16_t size);
int16_t SPI3_Receive_Buffer(uint8_t* buffer, uint16_t size);

#ifdef __cplusplus
}
#endif

#endif