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
/* SPI Speed Change ***********************************************/
/******************************************************************/

void SPI1_Change_Speed(uint32_t MaxSpeed);
void SPI2_Change_Speed(uint32_t MaxSpeed);
void SPI3_Change_Speed(uint32_t MaxSpeed);

/******************************************************************/
/* SPI Initialization *********************************************/
/******************************************************************/

void SPI1_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha); // SSEL1 - PA4  // SCLK1 - PA5  // MISO1 - PA6  // MOSI1 - PA7  //
void SPI2_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha); // SSEL2 - PB12 // SCLK2 - PB13 // MISO2 - PB14 // MOSI2 - PB15 //
void SPI3_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha); // SSEL3 - PA15 // SCLK3 - PB3  // MISO3 - PB4  // MOSI3 - PB5  //

/******************************************************************/
/* SPI Transfer Blocking Functions ********************************/
/******************************************************************/

uint8_t SPI1_Transfer_Blocking(uint8_t c);
uint8_t SPI2_Transfer_Blocking(uint8_t c);
uint8_t SPI3_Transfer_Blocking(uint8_t c);
uint8_t SPI1_Receive_Blocking(void);
uint8_t SPI2_Receive_Blocking(void);
uint8_t SPI3_Receive_Blocking(void);

/******************************************************************/
/* SPI Transfer Buffer Functions **********************************/
/******************************************************************/

uint16_t SPI1_Transfer_Buffer(uint8_t* buffer, uint16_t size);
uint16_t SPI2_Transfer_Buffer(uint8_t* buffer, uint16_t size);
uint16_t SPI3_Transfer_Buffer(uint8_t* buffer, uint16_t size);
uint16_t SPI1_Receive_Buffer(uint8_t* buffer, uint16_t size);
uint16_t SPI2_Receive_Buffer(uint8_t* buffer, uint16_t size);
uint16_t SPI3_Receive_Buffer(uint8_t* buffer, uint16_t size);

extern SemaphoreHandle_t SPI1_Semaphore_Mutex;
extern SemaphoreHandle_t SPI2_Semaphore_Mutex;
extern SemaphoreHandle_t SPI3_Semaphore_Mutex;

__STATIC_FORCEINLINE void SPI1_CS_LOW(void) {
    xSemaphoreTake(SPI1_Semaphore_Mutex, portMAX_DELAY);
    GPIOA->BSRR = GPIO_BSRR_BR4_Msk;
}

__STATIC_FORCEINLINE void SPI1_CS_HIGH(void) {
    while(SPI1->SR & SPI_SR_BSY_Msk) {}
    GPIOA->BSRR = GPIO_BSRR_BS4_Msk;
    xSemaphoreGive(SPI1_Semaphore_Mutex);
}

__STATIC_FORCEINLINE void SPI2_CS_LOW(void) {
    xSemaphoreTake(SPI2_Semaphore_Mutex, portMAX_DELAY);
    GPIOB->BSRR = GPIO_BSRR_BR12_Msk;
}

__STATIC_FORCEINLINE void SPI2_CS_HIGH(void) {
    while(SPI2->SR & SPI_SR_BSY_Msk) {}
    GPIOB->BSRR = GPIO_BSRR_BS12_Msk;
    xSemaphoreGive(SPI2_Semaphore_Mutex);
}

__STATIC_FORCEINLINE void SPI3_CS_LOW(void) {
    xSemaphoreTake(SPI3_Semaphore_Mutex, portMAX_DELAY);
    GPIOA->BSRR = GPIO_BSRR_BR15_Msk;
}

__STATIC_FORCEINLINE void SPI3_CS_HIGH(void) {
    while(SPI3->SR & SPI_SR_BSY_Msk) {}
    GPIOA->BSRR = GPIO_BSRR_BS15_Msk;
    xSemaphoreGive(SPI3_Semaphore_Mutex);
}

#ifdef __cplusplus
}
#endif

#endif