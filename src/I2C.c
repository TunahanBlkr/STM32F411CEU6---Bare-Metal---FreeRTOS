#include "I2C.h"

SemaphoreHandle_t I2C1_Semaphore_Binary = NULL;
SemaphoreHandle_t I2C2_Semaphore_Binary = NULL;
SemaphoreHandle_t I2C3_Semaphore_Binary = NULL;

SemaphoreHandle_t I2C1_Semaphore_Mutex = NULL;
SemaphoreHandle_t I2C2_Semaphore_Mutex = NULL;
SemaphoreHandle_t I2C3_Semaphore_Mutex = NULL;

typedef struct {
    volatile uint8_t  addr;
    volatile uint8_t* buffer;
    volatile uint32_t size;
    volatile uint32_t index;
    volatile I2C_Status_t* status;
    volatile I2C_Stop_Generate_t stop;
} I2C_Context_t;

volatile I2C_Context_t I2C1_Context;
volatile I2C_Context_t I2C2_Context;
volatile I2C_Context_t I2C3_Context;

/***********************************************************************************************************************************/
/* Init Functions ******************************************************************************************************************/
/***********************************************************************************************************************************/

static void I2C_Common_Init(I2C_TypeDef* I2C, I2C_Speed_Mode_t mode) {
    I2C->CR1 &= ~I2C_CR1_PE_Msk; // Disable Peripheral
    while(I2C->CR1 & I2C_CR1_PE_Msk) {} // Wait Until It Truly Disables

    I2C->CR1 |=  I2C_CR1_SWRST_Msk; // Peripheral Software Reset
    I2C->CR1 &= ~I2C_CR1_SWRST_Msk; // Clear SWRST Bit So That Peripheral Doesn't Reset Itself Repeatedly

    I2C->CR2 |=  I2C_CR2_ITERREN;
    I2C->CR2 |=  APB1_CLK_FREQ / 1000000U; // FREQ[5:0] = 48 --- Because APB1 Clock Frequency is 48MHz

    if(mode == I2C_STANDART) {
        I2C->CCR &= ~I2C_CCR_FS_Msk; // Standart Mode

        I2C->CCR &= ~I2C_CCR_CCR_Msk; // Clear CCR Area
        I2C->CCR |=  APB1_CLK_FREQ / 200000U; // 48.000.000 / (2 * 100.000) = 240

        I2C->TRISE &= ~I2C_TRISE_TRISE_Msk;
        I2C->TRISE |= (APB1_CLK_FREQ / 1000000U) + 1U; // 49
    } else {
        I2C->CCR |=  I2C_CCR_FS_Msk; // Fast Mode
        I2C->CCR &= ~I2C_CCR_DUTY_Msk; // low_time = high_time * 2

        I2C->CCR &= ~I2C_CCR_CCR_Msk; // Clear CCR Area
        I2C->CCR |=  APB1_CLK_FREQ / 1200000U; // 48.000.000 / (3 * 400.000) = 40

        I2C->TRISE &= ~I2C_TRISE_TRISE_Msk;
        I2C->TRISE |= (uint32_t) ((APB1_CLK_FREQ*3U) / 10000000U) + 1U; // 15
    }

    // Peripheral Will Be Enabled Inside Other Init Functions
}

void I2C1_Init(I2C_Speed_Mode_t mode) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN_Msk; // I2C1 Clock Enable + GPIO Clock Enabled in startup.c
    __DSB(); __ISB();

    if(I2C1_Semaphore_Mutex == NULL)  I2C1_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(I2C1_Semaphore_Binary == NULL) I2C1_Semaphore_Binary = xSemaphoreCreateBinary();

    //GPIO_Init
    GPIOB->MODER   &= ~(GPIO_MODER_MODER6_Msk | GPIO_MODER_MODER7_Msk);
    GPIOB->MODER   |=  (0x2UL << GPIO_MODER_MODER6_Pos) | (0x2UL << GPIO_MODER_MODER7_Pos); // Alternate Mode

    GPIOB->OTYPER  |=  GPIO_OTYPER_OT6_Msk | GPIO_OTYPER_OT7_Msk; // Open-Drain

    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED6_Msk | GPIO_OSPEEDR_OSPEED7_Msk);
    GPIOB->OSPEEDR |=  (0x3UL << GPIO_OSPEEDR_OSPEED6_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED7_Pos); // High Speed

    GPIOB->PUPDR   &= ~(GPIO_PUPDR_PUPD6_Msk | GPIO_PUPDR_PUPD7_Msk);
    GPIOB->PUPDR   |=  (0x1UL << GPIO_PUPDR_PUPD6_Pos) | (0x1UL << GPIO_PUPDR_PUPD7_Pos); // Pull-Up

    GPIOB->AFR[0]  &= ~(GPIO_AFRL_AFSEL6_Msk | GPIO_AFRL_AFSEL7_Msk);
    GPIOB->AFR[0]  |=  (0x4UL << GPIO_AFRL_AFSEL6_Pos) | (0x4UL << GPIO_AFRL_AFSEL7_Pos); // Alternate Mode Selected as I2C1

    I2C_Common_Init(I2C1, mode);

    NVIC_SetPriority(I2C1_EV_IRQn, 5);
    NVIC_SetPriority(I2C1_ER_IRQn, 5);
    NVIC_EnableIRQ(I2C1_EV_IRQn);
    NVIC_EnableIRQ(I2C1_ER_IRQn);

    I2C1->CR1 |=  I2C_CR1_PE_Msk; // Enable Peripheral
}

void I2C2_Init(I2C_Speed_Mode_t mode) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN_Msk; // I2C2 Clock Enable + GPIO Clock Enabled in startup.c
    __DSB(); __ISB();

    if(I2C2_Semaphore_Mutex == NULL)  I2C2_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(I2C2_Semaphore_Binary == NULL) I2C2_Semaphore_Binary = xSemaphoreCreateBinary();
    
    //GPIO_Init
    GPIOB->MODER   &= ~(GPIO_MODER_MODER9_Msk | GPIO_MODER_MODER10_Msk);
    GPIOB->MODER   |=  (0x2UL << GPIO_MODER_MODER9_Pos) | (0x2UL << GPIO_MODER_MODER10_Pos); // Alternate Mode

    GPIOB->OTYPER  |=  GPIO_OTYPER_OT9_Msk | GPIO_OTYPER_OT10_Msk; // Open-Drain

    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED9_Msk | GPIO_OSPEEDR_OSPEED10_Msk);
    GPIOB->OSPEEDR |=  (0x3UL << GPIO_OSPEEDR_OSPEED9_Pos) | (0x3UL << GPIO_OSPEEDR_OSPEED10_Pos); // High Speed

    GPIOB->PUPDR   &= ~(GPIO_PUPDR_PUPD9_Msk | GPIO_PUPDR_PUPD10_Msk);
    GPIOB->PUPDR   |=  (0x1UL << GPIO_PUPDR_PUPD9_Pos) | (0x1UL << GPIO_PUPDR_PUPD10_Pos); // Pull-Up

    GPIOB->AFR[1]  &= ~(GPIO_AFRH_AFSEL9_Msk | GPIO_AFRH_AFSEL10_Msk);
    GPIOB->AFR[1]  |=  (0x9UL << GPIO_AFRH_AFSEL9_Pos) | (0x4UL << GPIO_AFRH_AFSEL10_Pos); // Alternate Mode Selected as I2C2

    I2C_Common_Init(I2C2, mode);

    NVIC_SetPriority(I2C2_EV_IRQn, 5);
    NVIC_SetPriority(I2C2_ER_IRQn, 5);
    NVIC_EnableIRQ(I2C2_EV_IRQn);
    NVIC_EnableIRQ(I2C2_ER_IRQn);

    I2C2->CR1 |=  I2C_CR1_PE_Msk; // Enable Peripheral
}

void I2C3_Init(I2C_Speed_Mode_t mode) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C3EN_Msk; // I2C3 Clock Enable + GPIO Clock Enabled in startup.c
    __DSB(); __ISB();

    if(I2C3_Semaphore_Mutex == NULL)  I2C3_Semaphore_Mutex = xSemaphoreCreateMutex();
    if(I2C3_Semaphore_Binary == NULL) I2C3_Semaphore_Binary = xSemaphoreCreateBinary();

    //GPIO_Init
    GPIOA->MODER   &= ~GPIO_MODER_MODER8_Msk;
    GPIOB->MODER   &= ~GPIO_MODER_MODER8_Msk;
    GPIOA->MODER   |= 0x2UL << GPIO_MODER_MODER8_Pos;
    GPIOB->MODER   |= 0x2UL << GPIO_MODER_MODER8_Pos; // Alternate Mode

    GPIOA->OTYPER  |= GPIO_OTYPER_OT8_Msk;
    GPIOB->OTYPER  |= GPIO_OTYPER_OT8_Msk; // Open-Drain

    GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED8_Msk;
    GPIOB->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED8_Msk;
    GPIOA->OSPEEDR |= 0x3UL << GPIO_OSPEEDR_OSPEED8_Pos;
    GPIOB->OSPEEDR |= 0x3UL << GPIO_OSPEEDR_OSPEED8_Pos; // High Speed

    GPIOA->PUPDR   &= ~GPIO_PUPDR_PUPD8_Msk;
    GPIOB->PUPDR   &= ~GPIO_PUPDR_PUPD8_Msk;
    GPIOA->PUPDR   |= 0x1UL << GPIO_PUPDR_PUPD8_Pos;
    GPIOB->PUPDR   |= 0x1UL << GPIO_PUPDR_PUPD8_Pos; // Pull-Up

    GPIOA->AFR[1]  &= ~GPIO_AFRH_AFSEL8_Msk;
    GPIOB->AFR[1]  &= ~GPIO_AFRH_AFSEL8_Msk;
    GPIOA->AFR[1]  |= 0x4UL << GPIO_AFRH_AFSEL8_Pos;
    GPIOB->AFR[1]  |= 0x9UL << GPIO_AFRH_AFSEL8_Pos; // Alternate Mode Selected as I2C3

    I2C_Common_Init(I2C3, mode);

    NVIC_SetPriority(I2C3_EV_IRQn, 5);
    NVIC_SetPriority(I2C3_ER_IRQn, 5);
    NVIC_EnableIRQ(I2C3_EV_IRQn);
    NVIC_EnableIRQ(I2C3_ER_IRQn);

    I2C3->CR1 |=  I2C_CR1_PE_Msk; // Enable Peripheral
}

/***********************************************************************************************************************************/
/* Error Control Functions *********************************************************************************************************/
/***********************************************************************************************************************************/

/*
#define I2C_DONE_TIMEOUT_MS     100U
#define I2C_SPIN_TIMEOUT_MS      10U

#define I2C_DONE_TIMEOUT_TICKS  pdMS_TO_TICKS(I2C_DONE_TIMEOUT_MS)
#define I2C_SPIN_TIMEOUT_TICKS  pdMS_TO_TICKS(I2C_SPIN_TIMEOUT_MS)

static uint8_t I2C_Abort(I2C_TypeDef* I2C, volatile I2C_Context_t* I2C_Context, I2C_Status_t Err) {
    uint8_t aborted = 0;

    taskENTER_CRITICAL();
    if(I2C_Context->size != 0) {
        I2C->CR2 &= ~(I2C_CR2_ITBUFEN_Msk | I2C_CR2_ITEVTEN_Msk);
        I2C->CR1 &= ~I2C_CR1_POS_Msk;

        I2C_Speed_Mode_t mode = (I2C->CCR & I2C_CCR_FS_Msk) ? I2C_FAST : I2C_STANDART; // Read Before The Reset

        I2C->CR1 |=  I2C_CR1_SWRST_Msk;
        I2C->CR1 &= ~I2C_CR1_SWRST_Msk;
        I2C_Common_Init(I2C, mode);
        I2C->CR1 |= I2C_CR1_PE_Msk;

        if(I2C_Context->status != NULL) *I2C_Context->status = Err;
        I2C_Context->status = NULL;
        I2C_Context->size   = 0;

        aborted = 1;
    }
    taskEXIT_CRITICAL();

    return aborted;
}

static uint8_t I2C_WaitDone(I2C_TypeDef* I2C, volatile I2C_Context_t* I2C_Context, SemaphoreHandle_t I2C_Semaphore_Binary) {
    if(xSemaphoreTake(I2C_Semaphore_Binary, I2C_DONE_TIMEOUT_TICKS) == pdTRUE) return 1;

    if(I2C_Abort(I2C, I2C_Context, TIMEOUT_ERR)) return 0;

    // The ISR finished the transfer right at the deadline, so the token should be there now.
    return (xSemaphoreTake(I2C_Semaphore_Binary, 0) == pdTRUE) ? 1 : 0;
}
*/

/***********************************************************************************************************************************/
/* Begin/End Functions *************************************************************************************************************/
/***********************************************************************************************************************************/

void I2C1_beginTransfer(volatile I2C_Status_t* status_token) {
    if(I2C1_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C1_Semaphore_Mutex, portMAX_DELAY);
        xSemaphoreGive(I2C1_Semaphore_Binary);
    }

    if(status_token != NULL) *status_token = RUNNING;
}

void I2C1_endTransfer(volatile I2C_Status_t* status_token) {
    if(I2C1_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C1_Semaphore_Binary, portMAX_DELAY);
        xSemaphoreGive(I2C1_Semaphore_Mutex);
    }

    if(status_token != NULL) {
        if(*status_token == RUNNING) *status_token = COMPLETED;
    }
}

void I2C2_beginTransfer(volatile I2C_Status_t* status_token) {
    if(I2C2_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C2_Semaphore_Mutex, portMAX_DELAY);
        xSemaphoreGive(I2C2_Semaphore_Binary);
    }

    if(status_token != NULL) *status_token = RUNNING;
}

void I2C2_endTransfer(volatile I2C_Status_t* status_token) {
    if(I2C2_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C2_Semaphore_Binary, portMAX_DELAY);
        xSemaphoreGive(I2C2_Semaphore_Mutex);
    }

    if(status_token != NULL) {
        if(*status_token == RUNNING) *status_token = COMPLETED;
    }
}

void I2C3_beginTransfer(volatile I2C_Status_t* status_token) {
    if(I2C3_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C3_Semaphore_Mutex, portMAX_DELAY);
        xSemaphoreGive(I2C3_Semaphore_Binary);
    }

    if(status_token != NULL) *status_token = RUNNING;
}

void I2C3_endTransfer(volatile I2C_Status_t* status_token) {
    if(I2C3_Semaphore_Mutex != NULL) {
        xSemaphoreTake(I2C3_Semaphore_Binary, portMAX_DELAY);
        xSemaphoreGive(I2C3_Semaphore_Mutex);
    }

    if(status_token != NULL) {
        if(*status_token == RUNNING) *status_token = COMPLETED;
    }
}

/***********************************************************************************************************************************/
/* Transfer Functions **************************************************************************************************************/
/***********************************************************************************************************************************/

static void I2C_Transfer(I2C_TypeDef* I2C, volatile I2C_Context_t* I2C_Context, SemaphoreHandle_t I2C_Semaphore_Binary, uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    if(I2C_Semaphore_Binary == NULL) {
        if(status_token != NULL) *status_token = NON_INITIALIZED;
        return;
    }

    if(size == 0) {
        if(status_token != NULL) *status_token = ZERO_SIZE_ERROR;
        return;
    }
    
    xSemaphoreTake(I2C_Semaphore_Binary, portMAX_DELAY);
    
    if(status_token != NULL) {
        if(*status_token != RUNNING) {
            xSemaphoreGive(I2C_Semaphore_Binary);
            return;
        };
    }

    I2C_Context->addr    = addr;
    I2C_Context->buffer  = buffer;
    I2C_Context->index   = 0;
    I2C_Context->status  = status_token;
    I2C_Context->stop    = stop;
    I2C_Context->size    = size;

    while(I2C->CR1 & I2C_CR1_STOP_Msk) {}

    I2C->CR2 &= ~(I2C_CR2_ITEVTEN_Msk | I2C_CR2_ITBUFEN_Msk);
    I2C->CR1 |= I2C_CR1_ACK_Msk; // Active ACK Before Start
    I2C->CR1 |= I2C_CR1_START_Msk;

    while(!(I2C->SR1 & I2C_SR1_SB_Msk)) {
        if(I2C_Context->size == 0) return; // ER_IRQHandler Already Ended This Transfer
    }

    I2C->CR2 |= I2C_CR2_ITEVTEN_Msk;
}

/***********************************************************************************************************************************/
/* Read/Write Functions ************************************************************************************************************/
/***********************************************************************************************************************************/

void I2C1_Write(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C1, &I2C1_Context, I2C1_Semaphore_Binary, (addr << 1), buffer, size, stop, status_token); // LSB Is 0 For Write Operation
}

void I2C2_Write(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C2, &I2C2_Context, I2C2_Semaphore_Binary, (addr << 1), buffer, size, stop, status_token);
}

void I2C3_Write(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C3, &I2C3_Context, I2C3_Semaphore_Binary, (addr << 1), buffer, size, stop, status_token);
}

void I2C1_Read(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C1, &I2C1_Context, I2C1_Semaphore_Binary, ((addr << 1) | 0x01U), buffer, size, stop, status_token); // LSB Is 1 For Read Operation
}

void I2C2_Read(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C2, &I2C2_Context, I2C2_Semaphore_Binary, ((addr << 1) | 0x01U), buffer, size, stop, status_token);
}

void I2C3_Read(uint8_t addr, uint8_t *buffer, uint32_t size, volatile I2C_Stop_Generate_t stop, volatile I2C_Status_t* status_token) {
    I2C_Transfer(I2C3, &I2C3_Context, I2C3_Semaphore_Binary, ((addr << 1) | 0x01U), buffer, size, stop, status_token);
}

/***********************************************************************************************************************************/
/* Interrupts **********************************************************************************************************************/
/***********************************************************************************************************************************/

/* I2C_EV **************************************************************************************************************************/

static void Common_I2C_EV_IRQHandler(I2C_TypeDef* I2C, volatile I2C_Context_t* I2C_Context, SemaphoreHandle_t I2C_Semaphore_Binary, BaseType_t* xHigherPriorityTaskWoken) {
    if(I2C_Context->size == 0) return;
    uint32_t sr1 = I2C->SR1;

    if(sr1 & I2C_SR1_SB_Msk) {
        I2C->DR = I2C_Context->addr; // Send Address After Start Bit
        return;
    }

    if(sr1 & I2C_SR1_ADDR_Msk) {
        if((!(I2C_Context->addr & 1)) || (I2C_Context->size > 3)) {
            I2C->CR2 |= I2C_CR2_ITBUFEN_Msk;
        } else if(I2C_Context->size < 3) {
            I2C->CR1 &= ~I2C_CR1_ACK_Msk;
            if(I2C_Context->size == 2) {
                I2C->CR1 |= I2C_CR1_POS_Msk;
            }
        }

        uint32_t sr2 = I2C->SR2; // Clear ADDR Bit Before Read/Write Data
        (void)sr2;

        if((I2C_Context->addr & 1) && (I2C_Context->size == 1)) {
            if(I2C_Context->stop == I2C_STOP) I2C->CR1 |= I2C_CR1_STOP_Msk;
            I2C->CR2 |= I2C_CR2_ITBUFEN_Msk;
        }

        //This Mechanism Is Unnecessarily Complex. I Had To Consider Separate Cases For 1 Byte, 2 Bytes, 3 Bytes And More Than 3 Bytes

        return;
    }

    if(I2C_Context->addr & 1) {
        if(sr1 & I2C_SR1_BTF_Msk) {
            if((I2C_Context->size - I2C_Context->index) == 3) {
                I2C->CR1 &= ~I2C_CR1_ACK_Msk;
                *(I2C_Context->buffer + I2C_Context->index) = I2C->DR;
                I2C_Context->index++;
                return;

                //This Is The First Step For Finishing Receive Operation Of 3 Or More Bytes
            }

            if((I2C_Context->size - I2C_Context->index) == 2) {
                if(I2C_Context->stop == I2C_STOP) I2C->CR1 |= I2C_CR1_STOP_Msk;
                *(I2C_Context->buffer + I2C_Context->index) = I2C->DR;
                I2C_Context->index++;
                *(I2C_Context->buffer + I2C_Context->index) = I2C->DR;

                I2C->CR1 &= ~I2C_CR1_POS_Msk;
                I2C->CR2 &= ~I2C_CR2_ITEVTEN_Msk;

                I2C_Context->status = NULL;
                I2C_Context->size = 0;

                xSemaphoreGiveFromISR(I2C_Semaphore_Binary, xHigherPriorityTaskWoken);
                return;

                //This Is For Finishing Receive Operation Of 2 Or More Bytes
            }
        }

        if(sr1 & I2C_SR1_RXNE_Msk) {
            *(I2C_Context->buffer + I2C_Context->index) = I2C->DR;
            I2C_Context->index++;

            if(I2C_Context->size == 1) {

                I2C->CR2 &= ~(I2C_CR2_ITBUFEN_Msk | I2C_CR2_ITEVTEN_Msk);

                I2C_Context->status = NULL;
                I2C_Context->size = 0;

                xSemaphoreGiveFromISR(I2C_Semaphore_Binary, xHigherPriorityTaskWoken);
                return;
            }

            if((I2C_Context->size - I2C_Context->index) == 3) {
                I2C->CR2 &= ~I2C_CR2_ITBUFEN_Msk;
            }
        }
    } else {
        if(I2C_Context->index < I2C_Context->size) {
            if(sr1 & I2C_SR1_TXE_Msk) {
                I2C->DR = *(I2C_Context->buffer + I2C_Context->index);
                I2C_Context->index++;

                if(I2C_Context->index == I2C_Context->size) {
                    I2C->CR2 &= ~I2C_CR2_ITBUFEN_Msk;
                }

                return;
            }
        } else {
            if(sr1 & I2C_SR1_BTF_Msk) {
                if(I2C_Context->index == I2C_Context->size) {
                    if(I2C_Context->stop == I2C_STOP) I2C->CR1 |= I2C_CR1_STOP_Msk;

                    I2C->CR2 &= ~I2C_CR2_ITEVTEN_Msk;

                    I2C_Context->status = NULL;
                    I2C_Context->size = 0;

                    xSemaphoreGiveFromISR(I2C_Semaphore_Binary, xHigherPriorityTaskWoken);

                    return;

                    // This Is For Finishing The Write Operation.
                }
            }
        }
    }
}

/***********************************************************************************************************************************/

void I2C1_EV_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_EV_IRQHandler(I2C1, &I2C1_Context, I2C1_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void I2C2_EV_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_EV_IRQHandler(I2C2, &I2C2_Context, I2C2_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void I2C3_EV_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_EV_IRQHandler(I2C3, &I2C3_Context, I2C3_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/***********************************************************************************************************************************/

/* I2C_ER **************************************************************************************************************************/

static void Common_I2C_ER_IRQHandler(I2C_TypeDef* I2C, volatile I2C_Context_t* I2C_Context, SemaphoreHandle_t I2C_Semaphore_Binary, BaseType_t* xHigherPriorityTaskWoken) {
    uint32_t sr1 = I2C->SR1;
    uint32_t error_mask = (I2C_SR1_BERR_Msk | I2C_SR1_ARLO_Msk | I2C_SR1_AF_Msk);

    if (sr1 & error_mask) {
        I2C->SR1 = ~error_mask;

        if(I2C_Context->size == 0) return;

        I2C->CR2 &= ~(I2C_CR2_ITBUFEN_Msk | I2C_CR2_ITEVTEN_Msk);

        I2C->CR1 &= ~I2C_CR1_POS_Msk;

        if (sr1 & (I2C_SR1_ARLO_Msk | I2C_SR1_BERR_Msk)) {
            // Reset the Peripheral
            I2C_Speed_Mode_t mode = (I2C->CCR & I2C_CCR_FS_Msk) ? I2C_FAST : I2C_STANDART;

            I2C->CR1 |= I2C_CR1_SWRST_Msk;
            I2C->CR1 &= ~I2C_CR1_SWRST_Msk;
            
            I2C_Common_Init(I2C, mode);
            I2C->CR1 |= I2C_CR1_PE_Msk;
        } 
        else {
            // Generate STOP Bit For AF Flag
            I2C->CR1 |= I2C_CR1_STOP_Msk;
        }

        if(I2C_Context->status != NULL) {
            if     (sr1 & I2C_SR1_BERR_Msk   ) *I2C_Context->status = BERR_ERR;
            else if(sr1 & I2C_SR1_ARLO_Msk   ) *I2C_Context->status = ARLO_ERR;
            else if(sr1 & I2C_SR1_AF_Msk     ) *I2C_Context->status = AF_ERR;
        }
        I2C_Context->status = NULL;
        I2C_Context->size = 0;
            
        xSemaphoreGiveFromISR(I2C_Semaphore_Binary, xHigherPriorityTaskWoken);

        return;
    }
}

void I2C1_ER_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_ER_IRQHandler(I2C1, &I2C1_Context, I2C1_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void I2C2_ER_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_ER_IRQHandler(I2C2, &I2C2_Context, I2C2_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void I2C3_ER_IRQHandler(void) {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    Common_I2C_ER_IRQHandler(I2C3, &I2C3_Context, I2C3_Semaphore_Binary, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}