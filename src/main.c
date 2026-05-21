#include "stm32f411xe.h"
#include "FreeRTOS.h"
#include "task.h"

void BlinkPC13(void *pvParameters) {
    (void)pvParameters;

    GPIOC->MODER    = (GPIOC->MODER & ~GPIO_MODER_MODER13_Msk) | (1 << GPIO_MODER_MODER13_Pos); // 01 = General Purpose Output Mode
    GPIOC->OTYPER  &= ~GPIO_OTYPER_OT13_Msk;
    GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR13;
    GPIOC->PUPDR   &= ~GPIO_PUPDR_PUPD13_Msk;

    while(1) {
        GPIOC->BSRR = GPIO_BSRR_BS13_Msk; //PC13 Set, LED OFF
        vTaskDelay(pdMS_TO_TICKS(500));
        GPIOC->BSRR = GPIO_BSRR_BR13_Msk; //PC13 Clear, LED ON
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main() {

    xTaskCreate( BlinkPC13, "LED13", 128, NULL, 2, NULL );

    vTaskStartScheduler();

    while (1) {}

    return 0;
}