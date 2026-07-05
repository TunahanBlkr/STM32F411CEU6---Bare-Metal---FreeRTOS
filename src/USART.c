#include "USART.h"

volatile char USART1_TX_Buffer[USART_BUFFER_SIZE];
volatile char USART2_TX_Buffer[USART_BUFFER_SIZE];
volatile char USART6_TX_Buffer[USART_BUFFER_SIZE];

volatile char USART1_RX_Buffer[USART_BUFFER_SIZE];
volatile char USART2_RX_Buffer[USART_BUFFER_SIZE];
volatile char USART6_RX_Buffer[USART_BUFFER_SIZE];

StreamBufferHandle_t USART1_RX_StreamBuffer;
StreamBufferHandle_t USART2_RX_StreamBuffer;
StreamBufferHandle_t USART6_RX_StreamBuffer;

SemaphoreHandle_t USART1_TX_Semaphore_Mutex;
SemaphoreHandle_t USART2_TX_Semaphore_Mutex;
SemaphoreHandle_t USART6_TX_Semaphore_Mutex;

SemaphoreHandle_t USART1_RX_Semaphore_Mutex;
SemaphoreHandle_t USART2_RX_Semaphore_Mutex;
SemaphoreHandle_t USART6_RX_Semaphore_Mutex;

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
    __DSB(); __ISB();

    USART1_RX_StreamBuffer = xStreamBufferCreate(USART_BUFFER_SIZE, TRIGGER_LEVEL);
    USART1_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    USART1_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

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
    DMA_Init_Struct USART1_DMA_TX = {
        .DMA_Stream = USART1_TX_DMA_Stream,
        .channel = USART1_TX_DMA_Channel,
        .DMA_NDTR = 0,
        .PER_BASE_ADDR = (uint32_t) &(USART1->DR),
        .MEM_BASE_ADDR = (uint32_t) USART1_TX_Buffer,
        .pl_level = PL_MEDIUM,
        .direction = MEM_TO_PER
    };

    DMA_Init_Struct USART1_DMA_RX = {
        .DMA_Stream = USART1_RX_DMA_Stream,
        .channel = USART1_RX_DMA_Channel,
        .DMA_NDTR = USART_BUFFER_SIZE,
        .PER_BASE_ADDR = (uint32_t) &(USART1->DR),
        .MEM_BASE_ADDR = (uint32_t) USART1_RX_Buffer,
        .pl_level = PL_HIGH,
        .direction = PER_TO_MEM
    };

    DMA_StreamX_Init_For_Communication_Protocols(USART1_DMA_TX);
    DMA_StreamX_Init_For_Communication_Protocols(USART1_DMA_RX);

    USART_Common_Init(USART1, baudrate);

    NVIC_SetPriority(USART1_IRQn, 5);
    NVIC_EnableIRQ(USART1_IRQn);

    USART1_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    USART1->CR1 |= USART_CR1_UE_Msk; // USART Enable
}

void USART2_Init(uint32_t baudrate) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN_Msk; // USART2 Clock Enable + GPIO Clock Enabled in startup.c
    __DSB(); __ISB();
    
    USART2_RX_StreamBuffer = xStreamBufferCreate(USART_BUFFER_SIZE, TRIGGER_LEVEL);
    USART2_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    USART2_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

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
    DMA_Init_Struct USART2_DMA_TX = {
        .DMA_Stream = USART2_TX_DMA_Stream,
        .channel = USART2_TX_DMA_Channel,
        .DMA_NDTR = 0,
        .PER_BASE_ADDR = (uint32_t) &(USART2->DR),
        .MEM_BASE_ADDR = (uint32_t) USART2_TX_Buffer,
        .pl_level = PL_MEDIUM,
        .direction = MEM_TO_PER
    };

    DMA_Init_Struct USART2_DMA_RX = {
        .DMA_Stream = USART2_RX_DMA_Stream,
        .channel = USART2_RX_DMA_Channel,
        .DMA_NDTR = USART_BUFFER_SIZE,
        .PER_BASE_ADDR = (uint32_t) &(USART2->DR),
        .MEM_BASE_ADDR = (uint32_t) USART2_RX_Buffer,
        .pl_level = PL_HIGH,
        .direction = PER_TO_MEM
    };

    DMA_StreamX_Init_For_Communication_Protocols(USART2_DMA_TX);
    DMA_StreamX_Init_For_Communication_Protocols(USART2_DMA_RX);

    USART_Common_Init(USART2, baudrate);

    NVIC_SetPriority(USART2_IRQn, 5);
    NVIC_EnableIRQ(USART2_IRQn);

    USART2_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    USART2->CR1 |= USART_CR1_UE_Msk; // USART Enable
}

void USART6_Init(uint32_t baudrate) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN_Msk; // USART6 Clock Enable + GPIO Clock Enabled in startup.c
    __DSB(); __ISB();
    
    USART6_RX_StreamBuffer = xStreamBufferCreate(USART_BUFFER_SIZE, TRIGGER_LEVEL);
    USART6_TX_Semaphore_Mutex = xSemaphoreCreateMutex();
    USART6_RX_Semaphore_Mutex = xSemaphoreCreateMutex();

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
    DMA_Init_Struct USART6_DMA_TX = {
        .DMA_Stream = USART6_TX_DMA_Stream,
        .channel = USART6_TX_DMA_Channel,
        .DMA_NDTR = 0,
        .PER_BASE_ADDR = (uint32_t) &(USART6->DR),
        .MEM_BASE_ADDR = (uint32_t) USART6_TX_Buffer,
        .pl_level = PL_MEDIUM,
        .direction = MEM_TO_PER
    };

    DMA_Init_Struct USART6_DMA_RX = {
        .DMA_Stream = USART6_RX_DMA_Stream,
        .channel = USART6_RX_DMA_Channel,
        .DMA_NDTR = USART_BUFFER_SIZE,
        .PER_BASE_ADDR = (uint32_t) &(USART6->DR),
        .MEM_BASE_ADDR = (uint32_t) USART6_RX_Buffer,
        .pl_level = PL_HIGH,
        .direction = PER_TO_MEM
    };

    DMA_StreamX_Init_For_Communication_Protocols(USART6_DMA_TX);
    DMA_StreamX_Init_For_Communication_Protocols(USART6_DMA_RX);

    USART_Common_Init(USART6, baudrate);

    NVIC_SetPriority(USART6_IRQn, 5);
    NVIC_EnableIRQ(USART6_IRQn);

    USART6_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk; // DMA for USART6_RX Enable
    USART6->CR1 |= USART_CR1_UE_Msk; // USART6 Enable
}

/******************************************************************/
/* Read/Write Functions *******************************************/
/******************************************************************/

void USART1_Read(char* s, uint16_t size) {
    xSemaphoreTake(USART1_RX_Semaphore_Mutex, portMAX_DELAY);
    xStreamBufferReceive(USART1_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
    xSemaphoreGive(USART1_RX_Semaphore_Mutex);
}

int16_t USART1_Write(char* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;
    
    xSemaphoreTake(USART1_TX_Semaphore_Mutex, portMAX_DELAY);

    int16_t result = 0;
    if(DMA_StreamX_Ready_For_Communication_Protocols(USART1_TX_DMA_Stream)) {
        volatile char* dest = USART1_TX_Buffer;
        for(uint16_t i=0; i<size; i++) *dest++ = *s++;
        DMA_StreamX_Start(USART1_TX_DMA_Stream, size);
        result = size;
    }

    xSemaphoreGive(USART1_TX_Semaphore_Mutex);

    return result;
}

void USART2_Read(char* s, uint16_t size) {
    xSemaphoreTake(USART2_RX_Semaphore_Mutex, portMAX_DELAY);
    xStreamBufferReceive(USART2_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
    xSemaphoreGive(USART2_RX_Semaphore_Mutex);
}

int16_t USART2_Write(char* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;

    xSemaphoreTake(USART2_TX_Semaphore_Mutex, portMAX_DELAY);
    
    int16_t result = 0;
    if(DMA_StreamX_Ready_For_Communication_Protocols(USART2_TX_DMA_Stream)) {
        volatile char* dest = USART2_TX_Buffer;
        for(uint16_t i=0; i<size; i++) *dest++ = *s++;
        DMA_StreamX_Start(USART2_TX_DMA_Stream, size);
        result = size;
    }

    xSemaphoreGive(USART2_TX_Semaphore_Mutex);

    return result;
}

void USART6_Read(char* s, uint16_t size) {
    xSemaphoreTake(USART6_RX_Semaphore_Mutex, portMAX_DELAY);
    xStreamBufferReceive(USART6_RX_StreamBuffer, (void*) s, (size_t) size, portMAX_DELAY);
    xSemaphoreGive(USART6_RX_Semaphore_Mutex);
}

int16_t USART6_Write(char* s, uint16_t size) {
    if(size > USART_BUFFER_SIZE) return -1;

    xSemaphoreTake(USART6_TX_Semaphore_Mutex, portMAX_DELAY);
    
    int16_t result = 0;
    if(DMA_StreamX_Ready_For_Communication_Protocols(USART6_TX_DMA_Stream)) {
        volatile char* dest = USART6_TX_Buffer;
        for(uint16_t i=0; i<size; i++) *dest++ = *s++;
        DMA_StreamX_Start(USART6_TX_DMA_Stream, size);
        result = size;
    }

    xSemaphoreGive(USART6_TX_Semaphore_Mutex);

    return result;
}

/******************************************************************/
/* IDLE Interrupts ************************************************/
/******************************************************************/

void USART1_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if(USART1->SR & USART_SR_IDLE_Msk) {
        volatile uint32_t dummy;
        dummy = USART1->SR;
        dummy = USART1->DR; //IDLE Flag Clear Sequence
        (void)dummy;

        USART1_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk; // Disable DMA
        while (USART1_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

        uint16_t size = USART_BUFFER_SIZE - USART1_RX_DMA_Stream->NDTR; // Calculate the number of data bytes

        if(size > 0) xStreamBufferSendFromISR(USART1_RX_StreamBuffer, (void*) USART1_RX_Buffer, size, &xHigherPriorityTaskWoken);

        DMA2->HIFCR = 0x3D << 6; // Clear Flag
        USART1_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
        USART1_RX_DMA_Stream->M0AR = (uint32_t) USART1_RX_Buffer;

        USART1_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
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

        USART2_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk; // Disable DMA
        while (USART2_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

        uint16_t size = USART_BUFFER_SIZE - USART2_RX_DMA_Stream->NDTR; // Calculate the number of data bytes

        if(size > 0) xStreamBufferSendFromISR(USART2_RX_StreamBuffer, (void*) USART2_RX_Buffer, size, &xHigherPriorityTaskWoken);

        DMA1->HIFCR = 0x3D << 6; // Clear Flag
        USART2_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
        USART2_RX_DMA_Stream->M0AR = (uint32_t) USART2_RX_Buffer;

        USART2_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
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

        USART6_RX_DMA_Stream->CR &= ~DMA_SxCR_EN_Msk; // Disable DMA
        while (USART6_RX_DMA_Stream->CR & DMA_SxCR_EN_Msk) {}

        uint16_t size = USART_BUFFER_SIZE - USART6_RX_DMA_Stream->NDTR; // Calculate the number of data bytes

        if(size > 0) xStreamBufferSendFromISR(USART6_RX_StreamBuffer, (void*) USART6_RX_Buffer, size, &xHigherPriorityTaskWoken);

        DMA2->LIFCR = 0x3D << 6; // Clear Flag
        USART6_RX_DMA_Stream->NDTR = USART_BUFFER_SIZE;
        USART6_RX_DMA_Stream->M0AR = (uint32_t) USART6_RX_Buffer;

        USART6_RX_DMA_Stream->CR |= DMA_SxCR_EN_Msk;
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}