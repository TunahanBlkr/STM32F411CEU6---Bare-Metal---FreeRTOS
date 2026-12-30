#include "USART.h"

volatile uint8_t USART1_TX_Buffer[USART_BUFFER_SIZE];
volatile uint8_t USART2_TX_Buffer[USART_BUFFER_SIZE];
volatile uint8_t USART6_TX_Buffer[USART_BUFFER_SIZE];

volatile uint8_t USART1_RX_Buffer[USART_BUFFER_SIZE];
volatile uint8_t USART2_RX_Buffer[USART_BUFFER_SIZE];
volatile uint8_t USART6_RX_Buffer[USART_BUFFER_SIZE];

volatile uint16_t usart1_rx_read_head = 0;
volatile uint16_t usart2_rx_read_head = 0;
volatile uint16_t usart6_rx_read_head = 0;

StreamBufferHandle_t USART1_RX_StreamBuffer;
StreamBufferHandle_t USART2_RX_StreamBuffer;
StreamBufferHandle_t USART6_RX_StreamBuffer;

SemaphoreHandle_t USART1_TX_Semaphore_Binary;
SemaphoreHandle_t USART2_TX_Semaphore_Binary;
SemaphoreHandle_t USART6_TX_Semaphore_Binary;

SemaphoreHandle_t USART1_TX_Semaphore_Mutex;
SemaphoreHandle_t USART2_TX_Semaphore_Mutex;
SemaphoreHandle_t USART6_TX_Semaphore_Mutex;

SemaphoreHandle_t USART1_RX_Semaphore_Mutex;
SemaphoreHandle_t USART2_RX_Semaphore_Mutex;
SemaphoreHandle_t USART6_RX_Semaphore_Mutex;

__STATIC_FORCEINLINE void DMA2_Stream7_Flags_Clear(uint8_t msk) {
    DMA2->HIFCR = (msk) << 22;
}

__STATIC_FORCEINLINE void DMA2_Stream5_Flags_Clear(uint8_t msk) {
    DMA2->HIFCR = (msk) << 6;
}

__STATIC_FORCEINLINE void DMA1_Stream6_Flags_Clear(uint8_t msk) {
    DMA1->HIFCR = (msk) << 16;
}

__STATIC_FORCEINLINE void DMA1_Stream5_Flags_Clear(uint8_t msk) {
    DMA1->HIFCR = (msk) << 6;
}

__STATIC_FORCEINLINE void DMA2_Stream6_Flags_Clear(uint8_t msk) {
    DMA2->HIFCR = (msk) << 16;
}

__STATIC_FORCEINLINE void DMA2_Stream1_Flags_Clear(uint8_t msk) {
    DMA2->LIFCR = (msk) << 6;
}

#define USART1_TX_DMA_Flags_Clear DMA2_Stream7_Flags_Clear
#define USART1_RX_DMA_Flags_Clear DMA2_Stream5_Flags_Clear
#define USART2_TX_DMA_Flags_Clear DMA1_Stream6_Flags_Clear
#define USART2_RX_DMA_Flags_Clear DMA1_Stream5_Flags_Clear
#define USART6_TX_DMA_Flags_Clear DMA2_Stream6_Flags_Clear
#define USART6_RX_DMA_Flags_Clear DMA2_Stream1_Flags_Clear

/******************************************************************/
/* USART Initialization *******************************************/
/******************************************************************/

static void USART_Common_Init(USART_TypeDef* USART, uint32_t baudrate) {
    USART->CR1 = 0; // 1 Start bit - 8 Data bit - no Parity- Oversampling 16 - TX-RX disable - USART disable
    USART->CR2 = 0; // 1 Stop bit
    USART->CR3 = USART_CR3_DMAT_Msk | USART_CR3_DMAR_Msk; // DMA Active

    uint32_t ClockFreq = (USART == USART2) ? APB1_CLK_FREQ : APB2_CLK_FREQ; // APB1 for USART2 - APB2 for USART1/USART6
    USART->BRR = (uint32_t) (ClockFreq + (baudrate/2)) / baudrate; // Baudrate setting for Oversampling 16

    USART->CR1 = USART_CR1_IDLEIE_Msk | USART_CR1_TE_Msk | USART_CR1_RE_Msk; // IDLE Interrupt, Transmit, Receive Enable
}

void USART1_Init(uint32_t baudrate) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN_Msk; // USART1 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN_Msk;   // DMA2 Clock Enable
    __DSB(); __ISB();

    if(USART1_RX_StreamBuffer == NULL)     USART1_RX_StreamBuffer = xStreamBufferCreate(STREAM_BUFFER_SIZE, TRIGGER_LEVEL);
    if(USART1_TX_Semaphore_Binary == NULL) USART1_TX_Semaphore_Binary = xSemaphoreCreateBinary();
    if(USART1_TX_Semaphore_Mutex == NULL)  USART1_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(USART1_RX_Semaphore_Mutex == NULL)  USART1_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

    xSemaphoreGive(USART1_TX_Semaphore_Binary);

    //GPIO_Init
    GPIOA->MODER   &= ~(GPIO_MODER_MODER9_Msk | GPIO_MODER_MODER10_Msk);
    GPIOA->MODER   |=  (0x2UL << GPIO_MODER_MODER9_Pos) | (0x2UL << GPIO_MODER_MODER10_Pos); // Alternate Mode

    GPIOA->OTYPER  &= ~(GPIO_OTYPER_OT9_Msk | GPIO_OTYPER_OT10_Msk); // Push-Pull

    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED9_Msk | GPIO_OSPEEDR_OSPEED10_Msk);
    GPIOA->OSPEEDR |=  (0x1UL << GPIO_OSPEEDR_OSPEED9_Pos) | (0x1UL << GPIO_OSPEEDR_OSPEED10_Pos); // Medium Speed

    GPIOA->PUPDR   &= ~(GPIO_PUPDR_PUPD9_Msk | GPIO_PUPDR_PUPD10_Msk);
    GPIOA->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD10_Pos; // Pull-Up for USART1_RX

    GPIOA->AFR[1]  &= ~(GPIO_AFRH_AFSEL9_Msk | GPIO_AFRH_AFSEL10_Msk);
    GPIOA->AFR[1]  |=  (0x7UL << GPIO_AFRH_AFSEL9_Pos) | (0x7UL << GPIO_AFRH_AFSEL10_Pos); // Alternate Mode Selected as USART1

    //DMA_Init
    USART1_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART1_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    USART1_TX_DMA_Flags_Clear(0x3D);
    USART1_TX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(USART1_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_HIGH) | DMA_SxCR_DIR_SET(MEM_TO_PER);
    USART1_TX_DMA_Stream->CR  |= DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    USART1_TX_DMA_Stream->NDTR = 0;
    USART1_TX_DMA_Stream->PAR  = (uint32_t) &(USART1->DR); // DR_REGISTER_ADDR
    USART1_TX_DMA_Stream->M0AR = (uint32_t) USART1_TX_Buffer; // BUFFER_ADDR
    /**/
    USART1_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART1_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    USART1_RX_DMA_Flags_Clear(0x3D);
    USART1_RX_DMA_Stream->CR   = DMA_SxCR_CHSEL_SET(USART1_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_VERY_HIGH) | DMA_SxCR_DIR_SET(PER_TO_MEM);
    USART1_RX_DMA_Stream->CR  |= DMA_SxCR_MINC_Msk | DMA_SxCR_CIRC_Msk | DMA_SxCR_TCIE_Msk | DMA_SxCR_HTIE_Msk;
    USART1_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
    USART1_RX_DMA_Stream->PAR  = (uint32_t) &(USART1->DR); // DR_REGISTER_ADDR
    USART1_RX_DMA_Stream->M0AR = (uint32_t) USART1_RX_Buffer; // BUFFER_ADDR

    USART_Common_Init(USART1, baudrate);

    NVIC_SetPriority(DMA2_Stream7_IRQn, 5);
    NVIC_SetPriority(DMA2_Stream5_IRQn, 5);
    NVIC_SetPriority(USART1_IRQn, 5);
    
    NVIC_EnableIRQ(DMA2_Stream7_IRQn);
    NVIC_EnableIRQ(DMA2_Stream5_IRQn);
    NVIC_EnableIRQ(USART1_IRQn);

    USART1_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    USART1->CR1 |= USART_CR1_UE_Msk; // USART Enable
}

void USART2_Init(uint32_t baudrate) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN_Msk; // USART2 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN_Msk;   // DMA1 Clock Enable
    __DSB(); __ISB();
    
    if(USART2_RX_StreamBuffer == NULL)     USART2_RX_StreamBuffer = xStreamBufferCreate(STREAM_BUFFER_SIZE, TRIGGER_LEVEL);
    if(USART2_TX_Semaphore_Binary == NULL) USART2_TX_Semaphore_Binary = xSemaphoreCreateBinary();
    if(USART2_TX_Semaphore_Mutex == NULL)  USART2_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(USART2_RX_Semaphore_Mutex == NULL)  USART2_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

    xSemaphoreGive(USART2_TX_Semaphore_Binary);

    //GPIO_Init
    GPIOA->MODER   &= ~(GPIO_MODER_MODER2_Msk | GPIO_MODER_MODER3_Msk);
    GPIOA->MODER   |=  (0x2UL << GPIO_MODER_MODER2_Pos) | (0x2UL << GPIO_MODER_MODER3_Pos); // Alternate Mode

    GPIOA->OTYPER  &= ~(GPIO_OTYPER_OT2_Msk | GPIO_OTYPER_OT3_Msk); // Push-Pull

    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED2_Msk | GPIO_OSPEEDR_OSPEED3_Msk);
    GPIOA->OSPEEDR |=  (0x1UL << GPIO_OSPEEDR_OSPEED2_Pos) | (0x1UL << GPIO_OSPEEDR_OSPEED3_Pos); // Medium Speed

    GPIOA->PUPDR   &= ~(GPIO_PUPDR_PUPD2_Msk | GPIO_PUPDR_PUPD3_Msk);
    GPIOA->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD3_Pos; // Pull-Up for USART2_RX

    GPIOA->AFR[0]  &= ~(GPIO_AFRL_AFSEL2_Msk | GPIO_AFRL_AFSEL3_Msk);
    GPIOA->AFR[0]  |=  (0x7UL << GPIO_AFRL_AFSEL2_Pos) | (0x7UL << GPIO_AFRL_AFSEL3_Pos); // Alternate Mode Selected as USART2

    //DMA_Init
    USART2_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART2_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    USART2_TX_DMA_Flags_Clear(0x3D);
    USART2_TX_DMA_Stream->CR  = DMA_SxCR_CHSEL_SET(USART2_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_HIGH) | DMA_SxCR_DIR_SET(MEM_TO_PER);
    USART2_TX_DMA_Stream->CR |= DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    USART2_TX_DMA_Stream->NDTR = 0;
    USART2_TX_DMA_Stream->PAR  = (uint32_t) &(USART2->DR); // DR_REGISTER_ADDR
    USART2_TX_DMA_Stream->M0AR = (uint32_t) USART2_TX_Buffer; // BUFFER_ADDR
    /**/
    USART2_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART2_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    USART2_RX_DMA_Flags_Clear(0x3D);
    USART2_RX_DMA_Stream->CR  = DMA_SxCR_CHSEL_SET(USART2_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_VERY_HIGH) | DMA_SxCR_DIR_SET(PER_TO_MEM);
    USART2_RX_DMA_Stream->CR |= DMA_SxCR_MINC_Msk | DMA_SxCR_CIRC_Msk | DMA_SxCR_TCIE_Msk | DMA_SxCR_HTIE_Msk;
    USART2_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
    USART2_RX_DMA_Stream->PAR  = (uint32_t) &(USART2->DR); // DR_REGISTER_ADDR
    USART2_RX_DMA_Stream->M0AR = (uint32_t) USART2_RX_Buffer; // BUFFER_ADDR

    USART_Common_Init(USART2, baudrate);

    NVIC_SetPriority(DMA1_Stream6_IRQn, 5);
    NVIC_SetPriority(DMA1_Stream5_IRQn, 5);
    NVIC_SetPriority(USART2_IRQn, 5);
    
    NVIC_EnableIRQ(DMA1_Stream6_IRQn);
    NVIC_EnableIRQ(DMA1_Stream5_IRQn);
    NVIC_EnableIRQ(USART2_IRQn);

    USART2_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    USART2->CR1 |= USART_CR1_UE_Msk; // USART Enable
}

void USART6_Init(uint32_t baudrate) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN_Msk; // USART6 Clock Enable + GPIO Clock Enabled in startup.c
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN_Msk;   // DMA2 Clock Enable
    __DSB(); __ISB();
    
    if(USART6_RX_StreamBuffer == NULL)     USART6_RX_StreamBuffer = xStreamBufferCreate(STREAM_BUFFER_SIZE, TRIGGER_LEVEL);
    if(USART6_TX_Semaphore_Binary == NULL) USART6_TX_Semaphore_Binary = xSemaphoreCreateBinary();
    if(USART6_TX_Semaphore_Mutex == NULL)  USART6_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(USART6_RX_Semaphore_Mutex == NULL)  USART6_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

    xSemaphoreGive(USART6_TX_Semaphore_Binary);

    //GPIO_Init
    GPIOA->MODER   &= ~(GPIO_MODER_MODER11_Msk | GPIO_MODER_MODER12_Msk);
    GPIOA->MODER   |=  (0x2UL << GPIO_MODER_MODER11_Pos) | (0x2UL << GPIO_MODER_MODER12_Pos); // Alternate Mode

    GPIOA->OTYPER  &= ~(GPIO_OTYPER_OT11_Msk | GPIO_OTYPER_OT12_Msk); // Push-Pull

    GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED11_Msk | GPIO_OSPEEDR_OSPEED12_Msk);
    GPIOA->OSPEEDR |=  (0x1UL << GPIO_OSPEEDR_OSPEED11_Pos) | (0x1UL << GPIO_OSPEEDR_OSPEED12_Pos); // Medium Speed

    GPIOA->PUPDR   &= ~(GPIO_PUPDR_PUPD11_Msk | GPIO_PUPDR_PUPD12_Msk);
    GPIOA->PUPDR   |=  0x1UL << GPIO_PUPDR_PUPD12_Pos; // Pull-Up for USART6_RX

    GPIOA->AFR[1]  &= ~(GPIO_AFRH_AFSEL11_Msk | GPIO_AFRH_AFSEL12_Msk);
    GPIOA->AFR[1]  |=  (0x8UL << GPIO_AFRH_AFSEL11_Pos) | (0x8UL << GPIO_AFRH_AFSEL12_Pos); // Alternate Mode Selected as USART6

    //DMA_Init
    USART6_TX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART6_TX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

    USART6_TX_DMA_Flags_Clear(0x3D);
    USART6_TX_DMA_Stream->CR  = DMA_SxCR_CHSEL_SET(USART6_TX_DMA_Channel) | DMA_SxCR_PL_SET(PL_HIGH) | DMA_SxCR_DIR_SET(MEM_TO_PER);
    USART6_TX_DMA_Stream->CR |= DMA_SxCR_MINC_Msk | DMA_SxCR_TCIE_Msk;
    USART6_TX_DMA_Stream->NDTR = 0;
    USART6_TX_DMA_Stream->PAR  = (uint32_t) &(USART6->DR); // DR_REGISTER_ADDR
    USART6_TX_DMA_Stream->M0AR = (uint32_t) USART6_TX_Buffer; // BUFFER_ADDR
    /**/
    USART6_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk;
    while (USART6_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}
    
    USART6_RX_DMA_Flags_Clear(0x3D);
    USART6_RX_DMA_Stream->CR  = DMA_SxCR_CHSEL_SET(USART6_RX_DMA_Channel) | DMA_SxCR_PL_SET(PL_VERY_HIGH) | DMA_SxCR_DIR_SET(PER_TO_MEM);
    USART6_RX_DMA_Stream->CR |= DMA_SxCR_MINC_Msk | DMA_SxCR_CIRC_Msk | DMA_SxCR_TCIE_Msk | DMA_SxCR_HTIE_Msk;
    USART6_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
    USART6_RX_DMA_Stream->PAR  = (uint32_t) &(USART6->DR); // DR_REGISTER_ADDR
    USART6_RX_DMA_Stream->M0AR = (uint32_t) USART6_RX_Buffer; // BUFFER_ADDR

    USART_Common_Init(USART6, baudrate);

    NVIC_SetPriority(DMA2_Stream6_IRQn, 5);
    NVIC_SetPriority(DMA2_Stream1_IRQn, 5);
    NVIC_SetPriority(USART6_IRQn, 5);
    
    NVIC_EnableIRQ(DMA2_Stream6_IRQn);
    NVIC_EnableIRQ(DMA2_Stream1_IRQn);
    NVIC_EnableIRQ(USART6_IRQn);

    USART6_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk; // DMA for USART6_RX Enable
    USART6->CR1 |= USART_CR1_UE_Msk; // USART6 Enable
}

/******************************************************************/
/* ChangeBaudRate Functions ***************************************/
/******************************************************************/

static int8_t USART_Common_ChangeBaudRate(USART_TypeDef* USART, SemaphoreHandle_t tx_mutex, SemaphoreHandle_t tx_binary, uint32_t baudrate) {
    if(tx_mutex == NULL || tx_binary == NULL || baudrate == 0) return -1;

    uint32_t ClockFreq = (USART == USART2) ? APB1_CLK_FREQ : APB2_CLK_FREQ;
    uint32_t brr = (uint32_t) (ClockFreq + (baudrate/2)) / baudrate;
    if(brr < 16 || brr > 0xFFFF) return -1;

    xSemaphoreTake(tx_mutex, portMAX_DELAY);
    xSemaphoreTake(tx_binary, portMAX_DELAY);
    while(!(USART->SR & USART_SR_TC_Msk)) {}

    USART->CR1 &= ~USART_CR1_UE_Msk;
    USART->BRR  =  brr;
    USART->CR1 |=  USART_CR1_UE_Msk;

    xSemaphoreGive(tx_binary);
    xSemaphoreGive(tx_mutex);

    return 0;
}

int8_t USART1_ChangeBaudRate(uint32_t baudrate) {
    return USART_Common_ChangeBaudRate(USART1, USART1_TX_Semaphore_Mutex, USART1_TX_Semaphore_Binary, baudrate);
}

int8_t USART2_ChangeBaudRate(uint32_t baudrate) {
    return USART_Common_ChangeBaudRate(USART2, USART2_TX_Semaphore_Mutex, USART2_TX_Semaphore_Binary, baudrate);
}

int8_t USART6_ChangeBaudRate(uint32_t baudrate) {
    return USART_Common_ChangeBaudRate(USART6, USART6_TX_Semaphore_Mutex, USART6_TX_Semaphore_Binary, baudrate);
}


/******************************************************************/
/* Read/Write Functions *******************************************/
/******************************************************************/

void USART1_Read(uint8_t* s, uint16_t size) {
    if(size > 0) {
        xSemaphoreTake(USART1_RX_Semaphore_Mutex, portMAX_DELAY);
        xStreamBufferReceive(USART1_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
        xSemaphoreGive(USART1_RX_Semaphore_Mutex);
    }
}

int16_t USART1_Write(uint8_t* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;
    if(size == 0) return 0;
    
    xSemaphoreTake(USART1_TX_Semaphore_Mutex, portMAX_DELAY);
    __DSB(); __ISB();

    xSemaphoreTake(USART1_TX_Semaphore_Binary, portMAX_DELAY);
    __DSB(); __ISB();

    memcpy((void*) USART1_TX_Buffer, s, size);
    __DSB(); __ISB();

    USART1_TX_DMA_Flags_Clear(0x3D);
    USART1_TX_DMA_Stream->NDTR = size;
    USART1->SR = ~USART_SR_TC_Msk;
    USART1_TX_DMA_Stream->CR  |= DMA_SxCR_EN_Msk;

    xSemaphoreGive(USART1_TX_Semaphore_Mutex);

    return size;
}

void USART2_Read(uint8_t* s, uint16_t size) {
    if(size > 0) {
        xSemaphoreTake(USART2_RX_Semaphore_Mutex, portMAX_DELAY);
        xStreamBufferReceive(USART2_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
        xSemaphoreGive(USART2_RX_Semaphore_Mutex);
    }
}

int16_t USART2_Write(uint8_t* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;
    if(size == 0) return 0;
    
    xSemaphoreTake(USART2_TX_Semaphore_Mutex, portMAX_DELAY);
    __DSB(); __ISB();
    
    xSemaphoreTake(USART2_TX_Semaphore_Binary, portMAX_DELAY);
    __DSB(); __ISB();

    memcpy((void*) USART2_TX_Buffer, s, size);
    __DSB(); __ISB();
    
    USART2_TX_DMA_Flags_Clear(0x3D);
    USART2_TX_DMA_Stream->NDTR = size;
    USART2->SR = ~USART_SR_TC_Msk;
    USART2_TX_DMA_Stream->CR  |= DMA_SxCR_EN_Msk;

    xSemaphoreGive(USART2_TX_Semaphore_Mutex);

    return size;
}

void USART6_Read(uint8_t* s, uint16_t size) {
    if(size > 0) {
        xSemaphoreTake(USART6_RX_Semaphore_Mutex, portMAX_DELAY);
        xStreamBufferReceive(USART6_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
        xSemaphoreGive(USART6_RX_Semaphore_Mutex);
    }
}

int16_t USART6_Write(uint8_t* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;
    if(size == 0) return 0;
    
    xSemaphoreTake(USART6_TX_Semaphore_Mutex, portMAX_DELAY);
    __DSB(); __ISB();
    
    xSemaphoreTake(USART6_TX_Semaphore_Binary, portMAX_DELAY);
    __DSB(); __ISB();

    memcpy((void*) USART6_TX_Buffer, s, size);
    __DSB(); __ISB();

    USART6_TX_DMA_Flags_Clear(0x3D);
    USART6_TX_DMA_Stream->NDTR = size;
    USART6->SR = ~USART_SR_TC_Msk;
    USART6_TX_DMA_Stream->CR  |= DMA_SxCR_EN_Msk;

    xSemaphoreGive(USART6_TX_Semaphore_Mutex);

    return size;
}

/******************************************************************/
/* USART_Flush Functions ******************************************/
/******************************************************************/

int8_t USART1_Flush(void) {
    if(USART1_RX_StreamBuffer == NULL || USART1_RX_Semaphore_Mutex == NULL) return -1;

    if(xSemaphoreTake(USART1_RX_Semaphore_Mutex, 0) != pdTRUE) return -1;

    taskENTER_CRITICAL();

    usart1_rx_read_head = (USART_BUFFER_SIZE - USART1_RX_DMA_Stream->NDTR) % USART_BUFFER_SIZE;
    USART1_RX_DMA_Flags_Clear(0x30);
    BaseType_t ok = xStreamBufferReset(USART1_RX_StreamBuffer);

    taskEXIT_CRITICAL();

    xSemaphoreGive(USART1_RX_Semaphore_Mutex);
    return (ok == pdPASS) ? 0 : -1;
}

int8_t USART2_Flush(void) {
    if(USART2_RX_StreamBuffer == NULL || USART2_RX_Semaphore_Mutex == NULL) return -1;

    if(xSemaphoreTake(USART2_RX_Semaphore_Mutex, 0) != pdTRUE) return -1;

    taskENTER_CRITICAL();

    usart2_rx_read_head = (USART_BUFFER_SIZE - USART2_RX_DMA_Stream->NDTR) % USART_BUFFER_SIZE;
    USART2_RX_DMA_Flags_Clear(0x30);
    BaseType_t ok = xStreamBufferReset(USART2_RX_StreamBuffer);

    taskEXIT_CRITICAL();

    xSemaphoreGive(USART2_RX_Semaphore_Mutex);
    return (ok == pdPASS) ? 0 : -1;
}

int8_t USART6_Flush(void) {
    if(USART6_RX_StreamBuffer == NULL || USART6_RX_Semaphore_Mutex == NULL) return -1;

    if(xSemaphoreTake(USART6_RX_Semaphore_Mutex, 0) != pdTRUE) return -1;

    taskENTER_CRITICAL();

    usart6_rx_read_head = (USART_BUFFER_SIZE - USART6_RX_DMA_Stream->NDTR) % USART_BUFFER_SIZE;
    USART6_RX_DMA_Flags_Clear(0x30);
    BaseType_t ok = xStreamBufferReset(USART6_RX_StreamBuffer);

    taskEXIT_CRITICAL();

    xSemaphoreGive(USART6_RX_Semaphore_Mutex);
    return (ok == pdPASS) ? 0 : -1;
}

/******************************************************************/
/* Interrupts *****************************************************/
/******************************************************************/

/* USART1 ********************************************************/

void DMA2_Stream7_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA2->HISR & DMA_HISR_TCIF7_Msk) {
        DMA2_Stream7_Flags_Clear(0x20); // Clear TCIF Flag
        xSemaphoreGiveFromISR(USART1_TX_Semaphore_Binary, &xHigherPriorityTaskWoken);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void DMA2_Stream5_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA2->HISR & DMA_HISR_HTIF5_Msk) {
        DMA2_Stream5_Flags_Clear(0x10); // Clear HTIF Flag

        int16_t size = USART_BUFFER_SIZE/2 - usart1_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART1_RX_StreamBuffer, (void*) (USART1_RX_Buffer + usart1_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart1_rx_read_head = USART_BUFFER_SIZE/2;
        }
    }

    if(DMA2->HISR & DMA_HISR_TCIF5_Msk) {
        DMA2_Stream5_Flags_Clear(0x20); // Clear TCIF Flag

        int16_t size = USART_BUFFER_SIZE - usart1_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART1_RX_StreamBuffer, (void*) (USART1_RX_Buffer + usart1_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart1_rx_read_head = 0;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void USART1_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(USART1->SR & USART_SR_IDLE_Msk) {
        volatile uint32_t dummy;
        dummy = USART1->SR;
        dummy = USART1->DR; //IDLE Flag Clear Sequence
        (void)dummy;

        DMA2_Stream5_IRQHandler();

        int16_t size = USART_BUFFER_SIZE - USART1_RX_DMA_Stream->NDTR - usart1_rx_read_head; // Calculate the number of data bytes
        if(size > 0) { 
            xStreamBufferSendFromISR(USART1_RX_StreamBuffer, (void*) (USART1_RX_Buffer + usart1_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart1_rx_read_head = (usart1_rx_read_head + size) % USART_BUFFER_SIZE;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/*****************************************************************/

/* USART2 ********************************************************/

void DMA1_Stream6_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA1->HISR & DMA_HISR_TCIF6_Msk) {
        DMA1_Stream6_Flags_Clear(0x20); // Clear TCIF Flag
        xSemaphoreGiveFromISR(USART2_TX_Semaphore_Binary, &xHigherPriorityTaskWoken);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void DMA1_Stream5_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA1->HISR & DMA_HISR_HTIF5_Msk) {
        DMA1_Stream5_Flags_Clear(0x10); // Clear HTIF Flag

        int16_t size = USART_BUFFER_SIZE/2 - usart2_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART2_RX_StreamBuffer, (void*) (USART2_RX_Buffer + usart2_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart2_rx_read_head = USART_BUFFER_SIZE/2;
        }
    }

    if(DMA1->HISR & DMA_HISR_TCIF5_Msk) {
        DMA1_Stream5_Flags_Clear(0x20); // Clear TCIF Flag

        int16_t size = USART_BUFFER_SIZE - usart2_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART2_RX_StreamBuffer, (void*) (USART2_RX_Buffer + usart2_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart2_rx_read_head = 0;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void USART2_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(USART2->SR & USART_SR_IDLE_Msk) {
        volatile uint32_t dummy;
        dummy = USART2->SR;
        dummy = USART2->DR; //IDLE Flag Clear Sequence
        (void)dummy;

        DMA1_Stream5_IRQHandler();

        int16_t size = USART_BUFFER_SIZE - USART2_RX_DMA_Stream->NDTR - usart2_rx_read_head; // Calculate the number of data bytes
        if(size > 0) { 
            xStreamBufferSendFromISR(USART2_RX_StreamBuffer, (void*) (USART2_RX_Buffer + usart2_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart2_rx_read_head = (usart2_rx_read_head + size) % USART_BUFFER_SIZE;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/*****************************************************************/

/* USART6 ********************************************************/

void DMA2_Stream6_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA2->HISR & DMA_HISR_TCIF6_Msk) {
        DMA2_Stream6_Flags_Clear(0x20); // Clear TCIF Flag
        xSemaphoreGiveFromISR(USART6_TX_Semaphore_Binary, &xHigherPriorityTaskWoken);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void DMA2_Stream1_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(DMA2->LISR & DMA_LISR_HTIF1_Msk) {
        DMA2_Stream1_Flags_Clear(0x10); // Clear HTIF Flag

        int16_t size = USART_BUFFER_SIZE/2 - usart6_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART6_RX_StreamBuffer, (void*) (USART6_RX_Buffer + usart6_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart6_rx_read_head = USART_BUFFER_SIZE/2;
        }
    }

    if(DMA2->LISR & DMA_LISR_TCIF1_Msk) {
        DMA2_Stream1_Flags_Clear(0x20); // Clear TCIF Flag

        int16_t size = USART_BUFFER_SIZE - usart6_rx_read_head; // Calculate the number of data bytes
        if(size > 0) {
            xStreamBufferSendFromISR(USART6_RX_StreamBuffer, (void*) (USART6_RX_Buffer + usart6_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart6_rx_read_head = 0;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void USART6_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(USART6->SR & USART_SR_IDLE_Msk) {
        volatile uint32_t dummy;
        dummy = USART6->SR;
        dummy = USART6->DR; //IDLE Flag Clear Sequence
        (void)dummy;

        DMA2_Stream1_IRQHandler();

        int16_t size = USART_BUFFER_SIZE - USART6_RX_DMA_Stream->NDTR - usart6_rx_read_head; // Calculate the number of data bytes
        if(size > 0) { 
            xStreamBufferSendFromISR(USART6_RX_StreamBuffer, (void*) (USART6_RX_Buffer + usart6_rx_read_head), size, &xHigherPriorityTaskWoken);
            usart6_rx_read_head = (usart6_rx_read_head + size) % USART_BUFFER_SIZE;
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/*****************************************************************/