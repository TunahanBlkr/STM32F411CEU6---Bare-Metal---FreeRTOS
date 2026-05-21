    .syntax unified
    .cpu cortex-m4
    .fpu fpv4-sp-d16
    .thumb

    .section .isr_vector, "a"
    .align 2
    .globl vector_table
vector_table:
    .word   _vStackTop                                      /* StackTop*/
    .word   Reset_Handler                                   /* Reset Handler */
    .word   NMI_Handler                                     /* NMI Handler*/
    .word   HardFault_Handler                               /* Hard Fault Handler*/
    .word   MemManage_Handler                               /* MPU Fault Handler*/
    .word   BusFault_Handler                                /* Bus Fault Handler*/
    .word   UsageFault_Handler                              /* Usage Fault Handler*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   SVC_Handler                                     /* SVCall Handler*/
    .word   DebugMon_Handler                                /* Debug Monitor Handler*/
    .word   0                                               /* Reserved*/
    .word   PendSV_Handler                                  /* PendSV Handler*/
    .word   SysTick_Handler                                 /* SysTick Handler*/

                                                            /* External Interrupts*/
    .word   WWDG_IRQHandler                                 /* Window WatchDog interrupt*/
    .word   PVD_IRQHandler                                  /* PVD detection interrupt*/
    .word   TAMP_STAMP_IRQHandler                           /* Tamper and TimeStamps interrupt*/
    .word   RTC_WKUP_IRQHandler                             /* RTC Wakeup interrupt*/
    .word   FLASH_IRQHandler                                /* Flash interrupt*/
    .word   RCC_IRQHandler                                  /* RCC interrupt*/
    .word   EXTI0_IRQHandler                                /* EXTI Line0*/
    .word   EXTI1_IRQHandler                                /* EXTI Line1*/
    .word   EXTI2_IRQHandler                                /* EXTI Line2*/
    .word   EXTI3_IRQHandler                                /* EXTI Line3*/
    .word   EXTI4_IRQHandler                                /* EXTI Line4*/
    .word   DMA1_Stream0_IRQHandler                         /* DMA1 Stream0 interrupt*/
    .word   DMA1_Stream1_IRQHandler                         /* DMA1 Stream1 interrupt*/
    .word   DMA1_Stream2_IRQHandler                         /* DMA1 Stream2 interrupt*/
    .word   DMA1_Stream3_IRQHandler                         /* DMA1 Stream3 interrupt*/
    .word   DMA1_Stream4_IRQHandler                         /* DMA1 Stream4 interrupt*/
    .word   DMA1_Stream5_IRQHandler                         /* DMA1 Stream5 interrupt*/
    .word   DMA1_Stream6_IRQHandler                         /* DMA1 Stream6 interrupt*/
    .word   ADC_IRQHandler                                  /* ADC1, ADC2 and ADC3 interrupt*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   EXTI9_5_IRQHandler                              /* EXTI Line[5-9]*/
    .word   TIM1_BRK_TIM9_IRQHandler                        /* Timer1 Break and Timer9 interrupt*/
    .word   TIM1_UP_TIM10_IRQHandler                        /* Timer1 Update and Timer10 interrupt*/
    .word   TIM1_TRG_COM_TIM11_IRQHandler                   /* Timer1 Trigger and Commutation and Timer11 interrupt*/
    .word   TIM1_CC_IRQHandler                              /* Timer1 Capture Compare interrupt*/
    .word   TIM2_IRQHandler                                 /* Timer2 interrupt*/
    .word   TIM3_IRQHandler                                 /* Timer3 interrupt*/
    .word   TIM4_IRQHandler                                 /* Timer4 interrupt*/
    .word   I2C1_EV_IRQHandler                              /* I2C1 Event interrupt*/
    .word   I2C1_ER_IRQHandler                              /* I2C1 Error interrupt*/
    .word   I2C2_EV_IRQHandler                              /* I2C2 Event interrupt*/
    .word   I2C2_ER_IRQHandler                              /* I2C2 Error interrupt*/
    .word   SPI1_IRQHandler                                 /* SPI1 interrupt*/
    .word   SPI2_IRQHandler                                 /* SPI2 interrupt*/
    .word   USART1_IRQHandler                               /* USART1 interrupt*/
    .word   USART2_IRQHandler                               /* USART2 interrupt*/
    .word   0               				                /* Reserved*/
    .word   EXTI15_10_IRQHandler                            /* EXTI Line[10-15]*/
    .word   RTC_Alarm_IRQHandler                            /* RTC Alarm A and B*/
    .word   OTG_FS_WKUP_IRQHandler                          /* USB OTG FS Wakeup interrupt*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   DMA1_Stream7_IRQHandler                         /* DMA1 Stream7 interrupt*/
    .word   0                                               /* Reserved*/
    .word   SDIO_IRQHandler                                 /* SDIO interrupt*/
    .word   TIM5_IRQHandler                                 /* Timer5 interrupt*/
    .word   SPI3_IRQHandler                                 /* SPI3 interrupt*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   DMA2_Stream0_IRQHandler                         /* DMA2 Stream0 interrupt*/
    .word   DMA2_Stream1_IRQHandler                         /* DMA2 Stream1 interrupt*/
    .word   DMA2_Stream2_IRQHandler                         /* DMA2 Stream2 interrupt*/
    .word   DMA2_Stream3_IRQHandler                         /* DMA2 Stream3 interrupt*/
    .word   DMA2_Stream4_IRQHandler                         /* DMA2 Stream4 interrupt*/
    .word   0                    			                /* Reserved*/
    .word   0              					                /* Reserved*/
    .word   0              					                /* Reserved*/
    .word   0             					                /* Reserved*/
    .word   0              					                /* Reserved*/
    .word   0              					                /* Reserved*/
    .word   OTG_FS_IRQHandler                               /* USB OTG FS interrupt*/
    .word   DMA2_Stream5_IRQHandler                         /* DMA2 Stream5 interrupt*/
    .word   DMA2_Stream6_IRQHandler                         /* DMA2 Stream6 interrupt*/
    .word   DMA2_Stream7_IRQHandler                         /* DMA2 Stream7 interrupt*/
    .word   USART6_IRQHandler                               /* USART6 interrupt*/
    .word   I2C3_EV_IRQHandler                              /* I2C3 event interrupt*/
    .word   I2C3_ER_IRQHandler                              /* I2C3 error interrupt*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   FPU_IRQHandler                                  /* FPU interrupt*/
    .word   0                                               /* Reserved*/
    .word   0                                               /* Reserved*/
    .word   SPI4_IRQHandler                                 /* SPI4 interrupt*/
    .word   SPI5_IRQHandler                                 /* SPI5 interrupt*/

    .size   vector_table, . - vector_table

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DefaultISR
    .type DefaultISR, %function
DefaultISR:
    b DefaultISR
    .size DefaultISR, . - DefaultISR

    .section .text, "ax"
    .align 1
    .thumb_func
    .weak NMI_Handler
    .type NMI_Handler, %function
NMI_Handler:
    b NMI_Handler
    .size NMI_Handler, . - NMI_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak HardFault_Handler
    .type HardFault_Handler, %function
HardFault_Handler:
    b HardFault_Handler
    .size HardFault_Handler, . - HardFault_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak MemManage_Handler
    .type MemManage_Handler, %function
MemManage_Handler:
    b MemManage_Handler
    .size MemManage_Handler, . - MemManage_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak BusFault_Handler
    .type BusFault_Handler, %function
BusFault_Handler:
    b BusFault_Handler
    .size BusFault_Handler, . - BusFault_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak UsageFault_Handler
    .type UsageFault_Handler, %function
UsageFault_Handler:
    b UsageFault_Handler
    .size UsageFault_Handler, . - UsageFault_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SVC_Handler
    .type SVC_Handler, %function
SVC_Handler:
   b  SVC_Handler
   .size  SVC_Handler, . -  SVC_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DebugMon_Handler
    .type DebugMon_Handler, %function
DebugMon_Handler:
    b DebugMon_Handler
    .size DebugMon_Handler, . - DebugMon_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak PendSV_Handler
    .type PendSV_Handler, %function
PendSV_Handler:
    b PendSV_Handler
    .size PendSV_Handler, . - PendSV_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SysTick_Handler
    .type SysTick_Handler, %function
SysTick_Handler:
    b SysTick_Handler
    .size SysTick_Handler, . - SysTick_Handler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak WWDG_IRQHandler
    .type WWDG_IRQHandler, %function
WWDG_IRQHandler:
    b WWDG_IRQHandler
    .size WWDG_IRQHandler, . - WWDG_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak PVD_IRQHandler
    .type PVD_IRQHandler, %function
PVD_IRQHandler:
    b PVD_IRQHandler
    .size PVD_IRQHandler, . - PVD_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TAMP_STAMP_IRQHandler
    .type TAMP_STAMP_IRQHandler, %function
TAMP_STAMP_IRQHandler:
    b TAMP_STAMP_IRQHandler
    .size TAMP_STAMP_IRQHandler, . - TAMP_STAMP_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak RTC_WKUP_IRQHandler
    .type RTC_WKUP_IRQHandler, %function
RTC_WKUP_IRQHandler:
    b RTC_WKUP_IRQHandler
    .size RTC_WKUP_IRQHandler, . - RTC_WKUP_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak FLASH_IRQHandler
    .type FLASH_IRQHandler, %function
FLASH_IRQHandler:
    b FLASH_IRQHandler
    .size FLASH_IRQHandler, . - FLASH_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak RCC_IRQHandler
    .type RCC_IRQHandler, %function
RCC_IRQHandler:
    b RCC_IRQHandler
    .size RCC_IRQHandler, . - RCC_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI0_IRQHandler
    .type EXTI0_IRQHandler, %function
EXTI0_IRQHandler:
    b EXTI0_IRQHandler
    .size EXTI0_IRQHandler, . - EXTI0_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI1_IRQHandler
    .type EXTI1_IRQHandler, %function
EXTI1_IRQHandler:
    b EXTI1_IRQHandler
    .size EXTI1_IRQHandler, . - EXTI1_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI2_IRQHandler
    .type EXTI2_IRQHandler, %function
EXTI2_IRQHandler:
    b EXTI2_IRQHandler
    .size EXTI2_IRQHandler, . - EXTI2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI3_IRQHandler
    .type EXTI3_IRQHandler, %function
EXTI3_IRQHandler:
    b EXTI3_IRQHandler
    .size EXTI3_IRQHandler, . - EXTI3_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI4_IRQHandler
    .type EXTI4_IRQHandler, %function
EXTI4_IRQHandler:
    b EXTI4_IRQHandler
    .size EXTI4_IRQHandler, . - EXTI4_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream0_IRQHandler
    .type DMA1_Stream0_IRQHandler, %function
DMA1_Stream0_IRQHandler:
    b DMA1_Stream0_IRQHandler
    .size DMA1_Stream0_IRQHandler, . - DMA1_Stream0_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream1_IRQHandler
    .type DMA1_Stream1_IRQHandler, %function
DMA1_Stream1_IRQHandler:
    b DMA1_Stream1_IRQHandler
    .size DMA1_Stream1_IRQHandler, . - DMA1_Stream1_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream2_IRQHandler
    .type DMA1_Stream2_IRQHandler, %function
DMA1_Stream2_IRQHandler:
    b DMA1_Stream2_IRQHandler
    .size DMA1_Stream2_IRQHandler, . - DMA1_Stream2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream3_IRQHandler
    .type DMA1_Stream3_IRQHandler, %function
DMA1_Stream3_IRQHandler:
    b DMA1_Stream3_IRQHandler
    .size DMA1_Stream3_IRQHandler, . - DMA1_Stream3_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream4_IRQHandler
    .type DMA1_Stream4_IRQHandler, %function
DMA1_Stream4_IRQHandler:
    b DMA1_Stream4_IRQHandler
    .size DMA1_Stream4_IRQHandler, . - DMA1_Stream4_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream5_IRQHandler
    .type DMA1_Stream5_IRQHandler, %function
DMA1_Stream5_IRQHandler:
    b DMA1_Stream5_IRQHandler
    .size DMA1_Stream5_IRQHandler, . - DMA1_Stream5_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream6_IRQHandler
    .type DMA1_Stream6_IRQHandler, %function
DMA1_Stream6_IRQHandler:
    b DMA1_Stream6_IRQHandler
    .size DMA1_Stream6_IRQHandler, . - DMA1_Stream6_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak ADC_IRQHandler
    .type ADC_IRQHandler, %function
ADC_IRQHandler:
    b ADC_IRQHandler
    .size ADC_IRQHandler, . - ADC_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI9_5_IRQHandler
    .type EXTI9_5_IRQHandler, %function
EXTI9_5_IRQHandler:
    b EXTI9_5_IRQHandler
    .size EXTI9_5_IRQHandler, . - EXTI9_5_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM1_BRK_TIM9_IRQHandler
    .type TIM1_BRK_TIM9_IRQHandler, %function
TIM1_BRK_TIM9_IRQHandler:
    b TIM1_BRK_TIM9_IRQHandler
    .size TIM1_BRK_TIM9_IRQHandler, . - TIM1_BRK_TIM9_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM1_UP_TIM10_IRQHandler
    .type TIM1_UP_TIM10_IRQHandler, %function
TIM1_UP_TIM10_IRQHandler:
    b TIM1_UP_TIM10_IRQHandler
    .size TIM1_UP_TIM10_IRQHandler, . - TIM1_UP_TIM10_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM1_TRG_COM_TIM11_IRQHandler
    .type TIM1_TRG_COM_TIM11_IRQHandler, %function
TIM1_TRG_COM_TIM11_IRQHandler:
    b TIM1_TRG_COM_TIM11_IRQHandler
    .size TIM1_TRG_COM_TIM11_IRQHandler, . - TIM1_TRG_COM_TIM11_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM1_CC_IRQHandler
    .type TIM1_CC_IRQHandler, %function
TIM1_CC_IRQHandler:
    b TIM1_CC_IRQHandler
    .size TIM1_CC_IRQHandler, . - TIM1_CC_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM2_IRQHandler
    .type TIM2_IRQHandler, %function
TIM2_IRQHandler:
    b TIM2_IRQHandler
    .size TIM2_IRQHandler, . - TIM2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM3_IRQHandler
    .type TIM3_IRQHandler, %function
TIM3_IRQHandler:
    b TIM3_IRQHandler
    .size TIM3_IRQHandler, . - TIM3_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM4_IRQHandler
    .type TIM4_IRQHandler, %function
TIM4_IRQHandler:
    b TIM4_IRQHandler
    .size TIM4_IRQHandler, . - TIM4_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C1_EV_IRQHandler
    .type I2C1_EV_IRQHandler, %function
I2C1_EV_IRQHandler:
    b I2C1_EV_IRQHandler
    .size I2C1_EV_IRQHandler, . - I2C1_EV_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C1_ER_IRQHandler
    .type I2C1_ER_IRQHandler, %function
I2C1_ER_IRQHandler:
    b I2C1_ER_IRQHandler
    .size I2C1_ER_IRQHandler, . - I2C1_ER_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C2_EV_IRQHandler
    .type I2C2_EV_IRQHandler, %function
I2C2_EV_IRQHandler:
    b I2C2_EV_IRQHandler
    .size I2C2_EV_IRQHandler, . - I2C2_EV_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C2_ER_IRQHandler
    .type I2C2_ER_IRQHandler, %function
I2C2_ER_IRQHandler:
    b I2C2_ER_IRQHandler
    .size I2C2_ER_IRQHandler, . - I2C2_ER_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SPI1_IRQHandler
    .type SPI1_IRQHandler, %function
SPI1_IRQHandler:
    b SPI1_IRQHandler
    .size SPI1_IRQHandler, . - SPI1_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SPI2_IRQHandler
    .type SPI2_IRQHandler, %function
SPI2_IRQHandler:
    b SPI2_IRQHandler
    .size SPI2_IRQHandler, . - SPI2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak USART1_IRQHandler
    .type USART1_IRQHandler, %function
USART1_IRQHandler:
    b USART1_IRQHandler
    .size USART1_IRQHandler, . - USART1_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak USART2_IRQHandler
    .type USART2_IRQHandler, %function
USART2_IRQHandler:
    b USART2_IRQHandler
    .size USART2_IRQHandler, . - USART2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak EXTI15_10_IRQHandler
    .type EXTI15_10_IRQHandler, %function
EXTI15_10_IRQHandler:
    b EXTI15_10_IRQHandler
    .size EXTI15_10_IRQHandler, . - EXTI15_10_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak RTC_Alarm_IRQHandler
    .type RTC_Alarm_IRQHandler, %function
RTC_Alarm_IRQHandler:
    b RTC_Alarm_IRQHandler
    .size RTC_Alarm_IRQHandler, . - RTC_Alarm_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak OTG_FS_WKUP_IRQHandler
    .type OTG_FS_WKUP_IRQHandler, %function
OTG_FS_WKUP_IRQHandler:
    b OTG_FS_WKUP_IRQHandler
    .size OTG_FS_WKUP_IRQHandler, . - OTG_FS_WKUP_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA1_Stream7_IRQHandler
    .type DMA1_Stream7_IRQHandler, %function
DMA1_Stream7_IRQHandler:
    b DMA1_Stream7_IRQHandler
    .size DMA1_Stream7_IRQHandler, . - DMA1_Stream7_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SDIO_IRQHandler
    .type SDIO_IRQHandler, %function
SDIO_IRQHandler:
    b SDIO_IRQHandler
    .size SDIO_IRQHandler, . - SDIO_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak TIM5_IRQHandler
    .type TIM5_IRQHandler, %function
TIM5_IRQHandler:
    b TIM5_IRQHandler
    .size TIM5_IRQHandler, . - TIM5_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SPI3_IRQHandler
    .type SPI3_IRQHandler, %function
SPI3_IRQHandler:
    b SPI3_IRQHandler
    .size SPI3_IRQHandler, . - SPI3_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream0_IRQHandler
    .type DMA2_Stream0_IRQHandler, %function
DMA2_Stream0_IRQHandler:
    b DMA2_Stream0_IRQHandler
    .size DMA2_Stream0_IRQHandler, . - DMA2_Stream0_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream1_IRQHandler
    .type DMA2_Stream1_IRQHandler, %function
DMA2_Stream1_IRQHandler:
    b DMA2_Stream1_IRQHandler
    .size DMA2_Stream1_IRQHandler, . - DMA2_Stream1_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream2_IRQHandler
    .type DMA2_Stream2_IRQHandler, %function
DMA2_Stream2_IRQHandler:
    b DMA2_Stream2_IRQHandler
    .size DMA2_Stream2_IRQHandler, . - DMA2_Stream2_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream3_IRQHandler
    .type DMA2_Stream3_IRQHandler, %function
DMA2_Stream3_IRQHandler:
    b DMA2_Stream3_IRQHandler
    .size DMA2_Stream3_IRQHandler, . - DMA2_Stream3_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream4_IRQHandler
    .type DMA2_Stream4_IRQHandler, %function
DMA2_Stream4_IRQHandler:
    b DMA2_Stream4_IRQHandler
    .size DMA2_Stream4_IRQHandler, . - DMA2_Stream4_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak OTG_FS_IRQHandler
    .type OTG_FS_IRQHandler, %function
OTG_FS_IRQHandler:
    b OTG_FS_IRQHandler
    .size OTG_FS_IRQHandler, . - OTG_FS_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream5_IRQHandler
    .type DMA2_Stream5_IRQHandler, %function
DMA2_Stream5_IRQHandler:
    b DMA2_Stream5_IRQHandler
    .size DMA2_Stream5_IRQHandler, . - DMA2_Stream5_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream6_IRQHandler
    .type DMA2_Stream6_IRQHandler, %function
DMA2_Stream6_IRQHandler:
    b DMA2_Stream6_IRQHandler
    .size DMA2_Stream6_IRQHandler, . - DMA2_Stream6_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak DMA2_Stream7_IRQHandler
    .type DMA2_Stream7_IRQHandler, %function
DMA2_Stream7_IRQHandler:
    b DMA2_Stream7_IRQHandler
    .size DMA2_Stream7_IRQHandler, . - DMA2_Stream7_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak USART6_IRQHandler
    .type USART6_IRQHandler, %function
USART6_IRQHandler:
    b USART6_IRQHandler
    .size USART6_IRQHandler, . - USART6_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C3_EV_IRQHandler
    .type I2C3_EV_IRQHandler, %function
I2C3_EV_IRQHandler:
    b I2C3_EV_IRQHandler
    .size I2C3_EV_IRQHandler, . - I2C3_EV_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak I2C3_ER_IRQHandler
    .type I2C3_ER_IRQHandler, %function
I2C3_ER_IRQHandler:
    b I2C3_ER_IRQHandler
    .size I2C3_ER_IRQHandler, . - I2C3_ER_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak FPU_IRQHandler
    .type FPU_IRQHandler, %function
FPU_IRQHandler:
    b FPU_IRQHandler
    .size FPU_IRQHandler, . - FPU_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SPI4_IRQHandler
    .type SPI4_IRQHandler, %function
SPI4_IRQHandler:
    b SPI4_IRQHandler
    .size SPI4_IRQHandler, . - SPI4_IRQHandler

    .section .text, "ax", %progbits
    .align  1
    .thumb_func
    .weak SPI5_IRQHandler
    .type SPI5_IRQHandler, %function
SPI5_IRQHandler:
    b SPI5_IRQHandler
    .size SPI5_IRQHandler, . - SPI5_IRQHandler
