#include "stm32f411xe.h"

extern unsigned long __data_start__;
extern unsigned long __data_end__;
extern unsigned long __data_load__;
extern unsigned long __bss_start__;
extern unsigned long __bss_end__;

extern unsigned long __vectors_start__;
extern unsigned long _vStackTop;

static void ClockInit(void);
static void memory_copy(uint32_t *dest, const uint32_t *src, uint32_t *dest_end);
static void memory_clear(uint32_t *dest, uint32_t *dest_end);

extern int main();

void Reset_Handler(void) {
    __disable_irq();

    __set_MSP((uint32_t)&_vStackTop);

    SCB->VTOR = (uint32_t)&__vectors_start__;
    __DSB(); __ISB();

    memory_copy(&__data_start__, &__data_load__, &__data_end__);
    memory_clear(&__bss_start__, &__bss_end__);

    // enable FPU
    SCB->CPACR |= 0x00F00000;

    ClockInit();

    NVIC_SetPriorityGrouping(3);
    __DSB(); __ISB();

    __enable_irq();
    __DSB(); __ISB();

    main();

    while(1) {}
}

static void ClockInit(void) {
    //GPIO and PWR Clock Enable - Other Peripheral Clocks Must Be Enabled Before Using
    RCC->APB1ENR |= RCC_APB1ENR_PWREN_Msk;
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN_Msk | RCC_AHB1ENR_GPIOBEN_Msk | RCC_AHB1ENR_GPIOCEN_Msk;
    __DSB(); __ISB();

    // 96MHz Clock Needs Power Scale 1
    PWR->CR |= PWR_CR_VOS_Msk; // Scale 1 Mode

    FLASH->ACR = (FLASH->ACR & ~0xF) | 0x3; // 3 Wait-State

    RCC->CR |= RCC_CR_HSEON_Msk; // High-Speed External Clock Enable
    while(!(RCC->CR & RCC_CR_HSERDY_Msk)) {} // Wait Until High-Speed External Clock Is Ready

    uint32_t PLL = RCC->PLLCFGR; // 96MHz PLL_CLK - 48MHz USB_CLK (Q=4, P=2 (0), N=192, M=25) (PLL_CLK = SOURCE * N / (M*P)) (USB_CLK = SOURCE * N / (M*Q))
    PLL &= ~( RCC_PLLCFGR_PLLQ_Msk | RCC_PLLCFGR_PLLP_Msk | RCC_PLLCFGR_PLLN_Msk | RCC_PLLCFGR_PLLM_Msk );
    PLL |=  ( (4 << RCC_PLLCFGR_PLLQ_Pos) | (0 << RCC_PLLCFGR_PLLP_Pos) | (192 << RCC_PLLCFGR_PLLN_Pos) | (25 << RCC_PLLCFGR_PLLM_Pos) );

    RCC->PLLCFGR = PLL | RCC_PLLCFGR_PLLSRC_HSE_Msk; // SOURCE = HSE

    RCC->CR |= RCC_CR_PLLON_Msk; // PLL Enable
    while(!(RCC->CR & RCC_CR_PLLRDY_Msk)) {} // Wait Until PLL Is Ready

    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_SW_PLL; // Switch to PLL Clock, APB1 = PLL/2 = 48MHz
    while((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_PLL) {} // Wait Until PLL Locked

    FLASH->ACR |= FLASH_ACR_PRFTEN_Msk | FLASH_ACR_ICEN_Msk | FLASH_ACR_DCEN_Msk; // Cache Enable
}

static void memory_copy(uint32_t *dest, const uint32_t *src, uint32_t *dest_end) {
    if (dest == src)
        return;
    while (dest < dest_end)
    {
        *dest++ = *src++;
    }
}

static void memory_clear(uint32_t *dest, uint32_t *dest_end) {
    while (dest < dest_end)
    {
        *dest++ = 0;
    }
}