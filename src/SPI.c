#include "SPI.h"

volatile uint8_t SPI1_TX_Buffer[SPI_BUFFER_SIZE];
volatile uint8_t SPI2_TX_Buffer[SPI_BUFFER_SIZE];
volatile uint8_t SPI3_TX_Buffer[SPI_BUFFER_SIZE];

SemaphoreHandle_t SPI1_Semaphore_Binary = NULL;
SemaphoreHandle_t SPI2_Semaphore_Binary = NULL;
SemaphoreHandle_t SPI3_Semaphore_Binary = NULL;

SemaphoreHandle_t SPI1_Semaphore_Mutex = NULL;
SemaphoreHandle_t SPI2_Semaphore_Mutex = NULL;
SemaphoreHandle_t SPI3_Semaphore_Mutex = NULL;

__STATIC_FORCEINLINE void DMA2_Stream3_Flags_Clear(uint8_t msk) {
    DMA2->LIFCR = (msk) << 22;
}

__STATIC_FORCEINLINE void DMA2_Stream2_Flags_Clear(uint8_t msk) {
    DMA2->LIFCR = (msk) << 16;
}

__STATIC_FORCEINLINE void DMA1_Stream4_Flags_Clear(uint8_t msk) {
    DMA1->HIFCR = (msk) << 0;
}

__STATIC_FORCEINLINE void DMA1_Stream3_Flags_Clear(uint8_t msk) {
    DMA1->LIFCR = (msk) << 22;
}

__STATIC_FORCEINLINE void DMA1_Stream7_Flags_Clear(uint8_t msk) {
    DMA1->HIFCR = (msk) << 22;
}

__STATIC_FORCEINLINE void DMA1_Stream2_Flags_Clear(uint8_t msk) {
    DMA1->LIFCR = (msk) << 16;
}

#define SPI1_TX_DMA_Flags_Clear DMA2_Stream3_Flags_Clear
#define SPI1_RX_DMA_Flags_Clear DMA2_Stream2_Flags_Clear
#define SPI2_TX_DMA_Flags_Clear DMA1_Stream4_Flags_Clear
#define SPI2_RX_DMA_Flags_Clear DMA1_Stream3_Flags_Clear
#define SPI3_TX_DMA_Flags_Clear DMA1_Stream7_Flags_Clear
#define SPI3_RX_DMA_Flags_Clear DMA1_Stream2_Flags_Clear

/******************************************************************/
/* SPI Speed Change ***********************************************/
/******************************************************************/

static void SPI_Change_Speed(SPI_TypeDef* SPI, uint32_t MaxSpeed) {
    while(SPI->SR & SPI_SR_BSY_Msk) {}

    SPI->CR1 &= ~SPI_CR1_SPE_Msk;
    while(SPI->CR1 & SPI_CR1_SPE_Msk) {}

    uint8_t divider = 1;
    uint32_t ClockFreq = ((SPI == SPI2) || (SPI == SPI3)) ? APB1_CLK_FREQ : APB2_CLK_FREQ;
    while(((ClockFreq >> divider) > MaxSpeed) && (divider < 8)) divider++;

    SPI->CR1 &= ~SPI_CR1_BR_Msk;
    SPI->CR1 |= (divider - 1) << SPI_CR1_BR_Pos;

    SPI->CR1 |= SPI_CR1_SPE_Msk;
}

void SPI1_Change_Speed(uint32_t MaxSpeed) {
    SPI_Change_Speed(SPI1, MaxSpeed);
}

void SPI2_Change_Speed(uint32_t MaxSpeed) {
    SPI_Change_Speed(SPI2, MaxSpeed);
}

void SPI3_Change_Speed(uint32_t MaxSpeed) {
    SPI_Change_Speed(SPI3, MaxSpeed);
}

/******************************************************************/
/* SPI Initialization *********************************************/
/******************************************************************/

static void SPI_Common_Init(SPI_TypeDef* SPI, uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha) {
    SPI->CR1 = 0; // SPI Disable
    while(SPI->CR1 & SPI_CR1_SPE_Msk) {}

    uint32_t cr1 = SPI_CR1_SSM_Msk | SPI_CR1_SSI_Msk | SPI_CR1_MSTR_Msk;

    uint8_t divider = 1;
    uint32_t ClockFreq = ((SPI == SPI2) || (SPI == SPI3)) ? APB1_CLK_FREQ : APB2_CLK_FREQ;
    while(((ClockFreq >> divider) > MaxSpeed) && (divider < 8)) divider++;
    cr1 |= (divider - 1) << SPI_CR1_BR_Pos;

    if(bitOrder) cr1 |=  SPI_CR1_LSBFIRST_Msk;
    else         cr1 &= ~SPI_CR1_LSBFIRST_Msk;

    switch(pol_pha) {
    case CPOL_LOW_CPHA_LOW:   break;
    case CPOL_LOW_CPHA_HIGH:  cr1 |= SPI_CR1_CPHA_Msk; break;
    case CPOL_HIGH_CPHA_LOW:  cr1 |= SPI_CR1_CPOL_Msk; break;
    case CPOL_HIGH_CPHA_HIGH: cr1 |= SPI_CR1_CPOL_Msk | SPI_CR1_CPHA_Msk; break;
    }

    SPI->CR1 = cr1;
    SPI->CR2 = SPI_CR2_TXDMAEN_Msk | SPI_CR2_RXDMAEN_Msk;
}

void SPI1_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha) {
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN_Msk; // SPI1 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN_Msk; // DMA2 Clock Enable
    __DSB(); __ISB();

    if(SPI1_Semaphore_Mutex == NULL)  SPI1_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(SPI1_Semaphore_Binary == NULL) SPI1_Semaphore_Binary = xSemaphoreCreateBinary();

    //GPIO_Init
    //SSEL
    GPIOA->MODER   &= ~GPIO_MODER_MODER4_Msk;
    GPIOA->MODER   |=  0x1UL << GPIO_MODER_MODER4_Pos;

    GPIOA->OTYPER  &= ~GPIO_OTYPER_OT4_Msk;

    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED4_Msk;
    GPIOA->OSPEEDR |=  0x1UL << GPIO_OSPEEDR_OSPEED4_Pos;

    GPIOA->PUPDR   &= ~GPIO_PUPDR_PUPD4_Msk;

    GPIOA->BSRR     =  GPIO_BSRR_BS4_Msk;

    //SCLK, MISO, MOSI
    GPIOA->MODER   &= ~(GPIO_MODER_MODER5_Msk | GPIO_MODER_MODER6_Msk | GPIO_MODER_MODER7_Msk);
    GPIOA->MODER   |=  (0x2UL << GPIO_MODER_MODER5_Pos) | (0x2UL << GPIO_MODER_MODER6_Pos) | (0x2UL << GPIO_MODER_MODER7_Pos);

    GPIOA->OTYPER  &= ~(GPIO_OTYPER_OT5_Msk | GPIO_OTYPER_OT6_Msk | GPIO_OTYPER_OT7_Msk); // Push-Pull

    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED5_Msk | GPIO_OSPEEDR_OSPEED6_Msk | GPIO_OSPEEDR_OSPEED7_Msk);
    GPIOA->OSPEEDR |=  (0x3UL << GPIO_OSPEEDR_OSPEED5_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED6_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED7_Pos);

    GPIOA->PUPDR   &= ~(GPIO_PUPDR_PUPD5_Msk | GPIO_PUPDR_PUPD6_Msk | GPIO_PUPDR_PUPD7_Msk);
    GPIOA->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD6_Pos; // Pull-Up for MISO

    GPIOA->AFR[0]  &= ~(GPIO_AFRL_AFSEL5_Msk | GPIO_AFRL_AFSEL6_Msk | GPIO_AFRL_AFSEL7_Msk);
    GPIOA->AFR[0]  |=  (0x5UL << GPIO_AFRL_AFSEL5_Pos) | (0x5UL << GPIO_AFRL_AFSEL6_Pos) | (0x5UL << GPIO_AFRL_AFSEL7_Pos);

    //DMA_Init
    SPI1_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI1_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    SPI1_TX_DMA_Flags_Clear(0x3D);
    SPI1_TX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI1_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_LOW) | DMA_SxCR_DIR_SET(MEM_TO_PER) | DMA_SxCR_MINC_Msk;
    SPI1_TX_DMA_Stream->NDTR = 0;
    SPI1_TX_DMA_Stream->PAR  = (uint32_t) &(SPI1->DR); // DR_REGISTER_ADDR
    SPI1_TX_DMA_Stream->M0AR = (uint32_t) SPI1_TX_Buffer; // BUFFER_ADDR
    /**/
    SPI1_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI1_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    SPI1_RX_DMA_Flags_Clear(0x3D);
    SPI1_RX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI1_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_MEDIUM) | DMA_SxCR_DIR_SET(PER_TO_MEM) | DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    SPI1_RX_DMA_Stream->NDTR = 0;
    SPI1_RX_DMA_Stream->PAR  = (uint32_t) &(SPI1->DR); // DR_REGISTER_ADDR
    SPI1_RX_DMA_Stream->M0AR = 0; // BUFFER_ADDR

    SPI_Common_Init(SPI1, MaxSpeed, bitOrder, pol_pha);

    NVIC_SetPriority(DMA2_Stream2_IRQn, 5);
    NVIC_EnableIRQ(DMA2_Stream2_IRQn);

    SPI1->CR1 |= SPI_CR1_SPE_Msk;
}

void SPI2_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha) {
    RCC->APB1ENR |= RCC_APB1ENR_SPI2EN_Msk; // SPI2 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN_Msk; // DMA1 Clock Enable
    __DSB(); __ISB();

    if(SPI2_Semaphore_Mutex == NULL)  SPI2_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(SPI2_Semaphore_Binary == NULL) SPI2_Semaphore_Binary = xSemaphoreCreateBinary();

    //GPIO_Init
    //SSEL
    GPIOB->MODER   &= ~GPIO_MODER_MODER12_Msk;
    GPIOB->MODER   |=  0x1UL << GPIO_MODER_MODER12_Pos;

    GPIOB->OTYPER  &= ~GPIO_OTYPER_OT12_Msk;

    GPIOB->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED12_Msk;
    GPIOB->OSPEEDR |=  0x1UL << GPIO_OSPEEDR_OSPEED12_Pos;

    GPIOB->PUPDR   &= ~GPIO_PUPDR_PUPD12_Msk;

    GPIOB->BSRR     =  GPIO_BSRR_BS12_Msk;

    //SCLK, MISO, MOSI
    GPIOB->MODER   &= ~(GPIO_MODER_MODER13_Msk | GPIO_MODER_MODER14_Msk | GPIO_MODER_MODER15_Msk);
    GPIOB->MODER   |=  (0x2UL << GPIO_MODER_MODER13_Pos) | (0x2UL << GPIO_MODER_MODER14_Pos) | (0x2UL << GPIO_MODER_MODER15_Pos);

    GPIOB->OTYPER  &= ~(GPIO_OTYPER_OT13_Msk | GPIO_OTYPER_OT14_Msk | GPIO_OTYPER_OT15_Msk); // Push-Pull

    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED13_Msk | GPIO_OSPEEDR_OSPEED14_Msk | GPIO_OSPEEDR_OSPEED15_Msk);
    GPIOB->OSPEEDR |=  (0x3UL << GPIO_OSPEEDR_OSPEED13_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED14_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED15_Pos);

    GPIOB->PUPDR   &= ~(GPIO_PUPDR_PUPD13_Msk | GPIO_PUPDR_PUPD14_Msk | GPIO_PUPDR_PUPD15_Msk);
    GPIOB->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD14_Pos; // Pull-Up for MISO

    GPIOB->AFR[1]  &= ~(GPIO_AFRH_AFSEL13_Msk | GPIO_AFRH_AFSEL14_Msk | GPIO_AFRH_AFSEL15_Msk);
    GPIOB->AFR[1]  |=  (0x5UL << GPIO_AFRH_AFSEL13_Pos) | (0x5UL << GPIO_AFRH_AFSEL14_Pos) | (0x5UL << GPIO_AFRH_AFSEL15_Pos);

    //DMA_Init
    SPI2_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI2_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    SPI2_TX_DMA_Flags_Clear(0x3D);
    SPI2_TX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI2_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_LOW) | DMA_SxCR_DIR_SET(MEM_TO_PER) | DMA_SxCR_MINC_Msk;
    SPI2_TX_DMA_Stream->NDTR = 0;
    SPI2_TX_DMA_Stream->PAR  = (uint32_t) &(SPI2->DR); // DR_REGISTER_ADDR
    SPI2_TX_DMA_Stream->M0AR = (uint32_t) SPI2_TX_Buffer; // BUFFER_ADDR
    /**/
    SPI2_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI2_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    SPI2_RX_DMA_Flags_Clear(0x3D);
    SPI2_RX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI2_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_MEDIUM) | DMA_SxCR_DIR_SET(PER_TO_MEM) | DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    SPI2_RX_DMA_Stream->NDTR = 0;
    SPI2_RX_DMA_Stream->PAR  = (uint32_t) &(SPI2->DR); // DR_REGISTER_ADDR
    SPI2_RX_DMA_Stream->M0AR = 0; // BUFFER_ADDR

    SPI_Common_Init(SPI2, MaxSpeed, bitOrder, pol_pha);

    NVIC_SetPriority(DMA1_Stream3_IRQn, 5);
    NVIC_EnableIRQ(DMA1_Stream3_IRQn);

    SPI2->CR1 |= SPI_CR1_SPE_Msk;
}

void SPI3_Init(uint32_t MaxSpeed, SPI_BitOrder bitOrder, SPI_CPOL_CPHA pol_pha) {
    RCC->APB1ENR |= RCC_APB1ENR_SPI3EN_Msk; // SPI3 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN_Msk; // DMA1 Clock Enable
    __DSB(); __ISB();

    if(SPI3_Semaphore_Mutex == NULL)  SPI3_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(SPI3_Semaphore_Binary == NULL) SPI3_Semaphore_Binary = xSemaphoreCreateBinary();

    //GPIO_Init
    //SSEL
    GPIOA->MODER   &= ~GPIO_MODER_MODER15_Msk;
    GPIOA->MODER   |=  0x1UL << GPIO_MODER_MODER15_Pos;

    GPIOA->OTYPER  &= ~GPIO_OTYPER_OT15_Msk;

    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED15_Msk;
    GPIOA->OSPEEDR |=  0x1UL << GPIO_OSPEEDR_OSPEED15_Pos;

    GPIOA->PUPDR   &= ~GPIO_PUPDR_PUPD15_Msk;

    GPIOA->BSRR     =  GPIO_BSRR_BS15_Msk;

    //SCLK, MISO, MOSI
    GPIOB->MODER   &= ~(GPIO_MODER_MODER3_Msk | GPIO_MODER_MODER4_Msk | GPIO_MODER_MODER5_Msk);
    GPIOB->MODER   |=  (0x2UL << GPIO_MODER_MODER3_Pos) | (0x2UL << GPIO_MODER_MODER4_Pos) | (0x2UL << GPIO_MODER_MODER5_Pos);

    GPIOB->OTYPER  &= ~(GPIO_OTYPER_OT3_Msk | GPIO_OTYPER_OT4_Msk | GPIO_OTYPER_OT5_Msk); // Push-Pull

    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED3_Msk | GPIO_OSPEEDR_OSPEED4_Msk | GPIO_OSPEEDR_OSPEED5_Msk);
    GPIOB->OSPEEDR |=  (0x3UL << GPIO_OSPEEDR_OSPEED3_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED4_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED5_Pos);

    GPIOB->PUPDR   &= ~(GPIO_PUPDR_PUPD3_Msk | GPIO_PUPDR_PUPD4_Msk | GPIO_PUPDR_PUPD5_Msk);
    GPIOB->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD4_Pos; // Pull-Up for MISO

    GPIOB->AFR[0]  &= ~(GPIO_AFRL_AFSEL3_Msk | GPIO_AFRL_AFSEL4_Msk | GPIO_AFRL_AFSEL5_Msk);
    GPIOB->AFR[0]  |=  (0x6UL << GPIO_AFRL_AFSEL3_Pos) | (0x6UL << GPIO_AFRL_AFSEL4_Pos) | (0x6UL << GPIO_AFRL_AFSEL5_Pos);
    
    //DMA_Init
    SPI3_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI3_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    SPI3_TX_DMA_Flags_Clear(0x3D);
    SPI3_TX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI3_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_LOW) | DMA_SxCR_DIR_SET(MEM_TO_PER) | DMA_SxCR_MINC_Msk;
    SPI3_TX_DMA_Stream->NDTR = 0;
    SPI3_TX_DMA_Stream->PAR  = (uint32_t) &(SPI3->DR); // DR_REGISTER_ADDR
    SPI3_TX_DMA_Stream->M0AR = (uint32_t) SPI3_TX_Buffer; // BUFFER_ADDR
    /**/
    SPI3_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (SPI3_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    SPI3_RX_DMA_Flags_Clear(0x3D);
    SPI3_RX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(SPI3_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_MEDIUM) | DMA_SxCR_DIR_SET(PER_TO_MEM) | DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    SPI3_RX_DMA_Stream->NDTR = 0;
    SPI3_RX_DMA_Stream->PAR  = (uint32_t) &(SPI3->DR); // DR_REGISTER_ADDR
    SPI3_RX_DMA_Stream->M0AR = 0; // BUFFER_ADDR

    SPI_Common_Init(SPI3, MaxSpeed, bitOrder, pol_pha);

    NVIC_SetPriority(DMA1_Stream2_IRQn, 5);
    NVIC_EnableIRQ(DMA1_Stream2_IRQn);

    SPI3->CR1 |= SPI_CR1_SPE_Msk;
}

/******************************************************************/
/* SPI Transfer Blocking Functions ********************************/
/******************************************************************/

static uint8_t SPI_Transfer_Blocking(SPI_TypeDef* SPI, uint8_t c) {
    volatile uint16_t dummy;
    dummy = SPI->DR;
    dummy = SPI->SR;
    (void)dummy; // Clear Fault Flags

    while(!(SPI->SR & SPI_SR_TXE_Msk)) {}
    SPI->DR = c;
    while(!(SPI->SR & SPI_SR_RXNE_Msk)) {}
    uint8_t receive = SPI->DR;

    return receive;
}

uint8_t SPI1_Transfer_Blocking(uint8_t c) {
    return SPI_Transfer_Blocking(SPI1, c);
}

uint8_t SPI2_Transfer_Blocking(uint8_t c) {
    return SPI_Transfer_Blocking(SPI2, c);
}

uint8_t SPI3_Transfer_Blocking(uint8_t c) {
    return SPI_Transfer_Blocking(SPI3, c);
}

uint8_t SPI1_Receive_Blocking(void) {
    return SPI1_Transfer_Blocking(0xFF);
}

uint8_t SPI2_Receive_Blocking(void) {
    return SPI2_Transfer_Blocking(0xFF);
}

uint8_t SPI3_Receive_Blocking(void) {
    return SPI3_Transfer_Blocking(0xFF);
}

/******************************************************************/
/* SPI Transfer Buffer Functions **********************************/
/******************************************************************/

uint16_t SPI1_Transfer_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    volatile uint16_t dummy;
    dummy = SPI1->DR;
    dummy = SPI1->SR;
    (void)dummy; // Clear Fault Flags

    SPI1_RX_DMA_Stream->M0AR = (uint32_t) buffer;
    __DSB(); __ISB();

    memcpy((void*) SPI1_TX_Buffer, buffer, size);
    __DSB(); __ISB();

    SPI1_RX_DMA_Flags_Clear(0x3D);
    SPI1_TX_DMA_Flags_Clear(0x3D);

    SPI1_RX_DMA_Stream->NDTR = size;
    SPI1_TX_DMA_Stream->NDTR = size;

    SPI1_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    SPI1_TX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;

    // Binary Semaphore will be given inside DMA Transfer Complete Interrupt
    xSemaphoreTake(SPI1_Semaphore_Binary, portMAX_DELAY);

    return size;
}

uint16_t SPI2_Transfer_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    volatile uint16_t dummy;
    dummy = SPI2->DR;
    dummy = SPI2->SR;
    (void)dummy; // Clear Fault Flags

    SPI2_RX_DMA_Stream->M0AR = (uint32_t) buffer;
    __DSB(); __ISB();

    memcpy((void*) SPI2_TX_Buffer, buffer, size);
    __DSB(); __ISB();

    SPI2_RX_DMA_Flags_Clear(0x3D);
    SPI2_TX_DMA_Flags_Clear(0x3D);

    SPI2_RX_DMA_Stream->NDTR = size;
    SPI2_TX_DMA_Stream->NDTR = size;

    SPI2_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    SPI2_TX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;

    // Binary Semaphore will be given inside DMA Transfer Complete Interrupt
    xSemaphoreTake(SPI2_Semaphore_Binary, portMAX_DELAY);

    return size;
}

uint16_t SPI3_Transfer_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    volatile uint16_t dummy;
    dummy = SPI3->DR;
    dummy = SPI3->SR;
    (void)dummy; // Clear Fault Flags

    SPI3_RX_DMA_Stream->M0AR = (uint32_t) buffer;
    __DSB(); __ISB();

    memcpy((void*) SPI3_TX_Buffer, buffer, size);
    __DSB(); __ISB();

    SPI3_RX_DMA_Flags_Clear(0x3D);
    SPI3_TX_DMA_Flags_Clear(0x3D);

    SPI3_RX_DMA_Stream->NDTR = size;
    SPI3_TX_DMA_Stream->NDTR = size;

    SPI3_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    SPI3_TX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;

    // Binary Semaphore will be given inside DMA Transfer Complete Interrupt
    xSemaphoreTake(SPI3_Semaphore_Binary, portMAX_DELAY);

    return size;
}

uint16_t SPI1_Receive_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    memset(buffer, 0xFF, size);
    __DSB(); __ISB();

    SPI1_Transfer_Buffer(buffer, size);

    return size;
}

uint16_t SPI2_Receive_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    memset(buffer, 0xFF, size);
    __DSB(); __ISB();

    SPI2_Transfer_Buffer(buffer, size);

    return size;
}

uint16_t SPI3_Receive_Buffer(uint8_t* buffer, uint16_t size) {
    if((size > SPI_BUFFER_SIZE) || (size == 0)) return 0;

    memset(buffer, 0xFF, size);
    __DSB(); __ISB();

    SPI3_Transfer_Buffer(buffer, size);

    return size;
}

/******************************************************************/
/* Transfer Complete Interrupts ***********************************/
/******************************************************************/

void DMA2_Stream2_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    DMA2_Stream2_Flags_Clear(0x3D);
    DMA2_Stream3_Flags_Clear(0x3D);

    SPI1_TX_DMA_Stream->M0AR = (uint32_t) SPI1_TX_Buffer;

    xSemaphoreGiveFromISR(SPI1_Semaphore_Binary, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void DMA1_Stream3_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    DMA1_Stream3_Flags_Clear(0x3D);
    DMA1_Stream4_Flags_Clear(0x3D);

    SPI2_TX_DMA_Stream->M0AR = (uint32_t) SPI2_TX_Buffer;

    xSemaphoreGiveFromISR(SPI2_Semaphore_Binary, &xHigherPriorityTaskWoken);
    
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void DMA1_Stream2_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    DMA1_Stream2_Flags_Clear(0x3D);
    DMA1_Stream7_Flags_Clear(0x3D);

    SPI3_TX_DMA_Stream->M0AR = (uint32_t) SPI3_TX_Buffer;

    xSemaphoreGiveFromISR(SPI3_Semaphore_Binary, &xHigherPriorityTaskWoken);
    
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}