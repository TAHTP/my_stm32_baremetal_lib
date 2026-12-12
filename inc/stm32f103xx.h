/**
 * @file      stm32f103xx.h
 * @brief     Header of stm32f103xx register layer
 * @author    tuan anh
 * @copyright BSD-3-Clause
 *
 */
#ifndef STM32F103XX_H_
#define STM32F103XX_H_

#include <stdint.h>

/* ==================================================================== */
/* Base Addresses for Flash and System Memories                         */
/* ==================================================================== */
#define Flash_Memory_BASE 0x08000000UL
#define System_Memory_BASE 0x1FFFF000UL
#define SRAM_BASE 0x20000000UL

#define Peripherals_BASE 0x40000000UL
#define Cortex_M3_Internal_Peripherals_BASE 0xE0000000UL

/* ==================================================================== */
/* Core NVIC Registers (Cortex-M3 Internal Peripherals)                 */
/* ==================================================================== */
#define NVIC_BASE 0xE000E100UL

/* Interrupt Set-Enable Registers */
#define NVIC_ISER0 *(volatile uint32_t *)(NVIC_BASE + 0x000UL)
#define NVIC_ISER1 *(volatile uint32_t *)(NVIC_BASE + 0x004UL)
#define NVIC_ISER2 *(volatile uint32_t *)(NVIC_BASE + 0x008UL)

/* Interrupt Clear-Enable Registers */
#define NVIC_ICER0 *(volatile uint32_t *)(NVIC_BASE + 0x080UL)
#define NVIC_ICER1 *(volatile uint32_t *)(NVIC_BASE + 0x084UL)
#define NVIC_ICER2 *(volatile uint32_t *)(NVIC_BASE + 0x088UL)

/* Interrupt Set-Pending Registers */
#define NVIC_ISPR0 *(volatile uint32_t *)(NVIC_BASE + 0x100UL)
#define NVIC_ISPR1 *(volatile uint32_t *)(NVIC_BASE + 0x104UL)
#define NVIC_ISPR2 *(volatile uint32_t *)(NVIC_BASE + 0x108UL)

/* Interrupt Clear-Pending Registers */
#define NVIC_ICPR0 *(volatile uint32_t *)(NVIC_BASE + 0x180UL)
#define NVIC_ICPR1 *(volatile uint32_t *)(NVIC_BASE + 0x184UL)
#define NVIC_ICPR2 *(volatile uint32_t *)(NVIC_BASE + 0x188UL)

/* Interrupt Active Bit Registers */
#define NVIC_IABR0 *(volatile uint32_t *)(NVIC_BASE + 0x200UL)
#define NVIC_IABR1 *(volatile uint32_t *)(NVIC_BASE + 0x204UL)
#define NVIC_IABR2 *(volatile uint32_t *)(NVIC_BASE + 0x208UL)
/* ==================================================================== */
/* SysTick base address                                                   */
/* ==================================================================== */
#define SysTick_BASE 0xE000E010UL
/* ==================================================================== */
/* Bus Base Addresses                                                   */
/* ==================================================================== */
#define APB1_BASE (Peripherals_BASE + 0x00000000UL)
#define APB2_BASE (Peripherals_BASE + 0x00010000UL)
#define AHB_BASE (Peripherals_BASE + 0x00020000UL)

/* ==================================================================== */
/* AHB Peripherals Base Addresses                                       */
/* ==================================================================== */
#define RCC_BASE (AHB_BASE + 0x1000UL) /* 0x40021000UL */

/* ==================================================================== */
/* APB2 Peripherals Base Addresses (Corrected according to RM0008)       */
/* ==================================================================== */

#define AFIO_BASE (APB2_BASE + 0x0000UL)   /* 0x40010000UL */
#define EXTI_BASE (APB2_BASE + 0x0400UL)   /* 0x40010400UL */
#define GPIOA_BASE (APB2_BASE + 0x0800UL)  /* 0x40010800UL */
#define GPIOB_BASE (APB2_BASE + 0x0C00UL)  /* 0x40010C00UL */
#define GPIOC_BASE (APB2_BASE + 0x1000UL)  /* 0x40011000UL */
#define GPIOD_BASE (APB2_BASE + 0x1400UL)  /* 0x40011400UL */
#define GPIOE_BASE (APB2_BASE + 0x1800UL)  /* 0x40011800UL */
#define USART1_BASE (APB2_BASE + 0x3800UL) /*0x40013800UL*/

/* ==================================================================== */
/* APB1 Peripherals Base Addresses (Corrected according to RM0008)       */
/* ==================================================================== */
#define USART2_BASE (APB1_BASE + 0x4400UL) /*0x40004400UL*/
#define USART3_BASE (APB1_BASE + 0x4800UL) /*0x40004800UL*/
#define USART4_BASE (APB1_BASE + 0x4C00UL) /*0x40004C00UL*/
#define USART5_BASE (APB1_BASE + 0x5000UL) /*0x40005000UL*/
#define bxCAN1_BASE (APB1_BASE + 0x6400UL) /*0x40006400UL*/
/* ==================================================================== */
/* Peripheral Register Structures                                       */
/* ==================================================================== */
/*=========================================================================
 *FLASH_register_interfaces  */
/*=========================================================================*/

#define FLASH_R_BASE (0x40022000UL)
/* Reset and Clock Control (RCC) Register Map */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef_t;

/* Alternate Function I/O (AFIO) Register Map */
typedef struct {
    volatile uint32_t EVCR;
    volatile uint32_t MAPR;
    union {
        struct {
            volatile uint32_t EXTICR1;
            volatile uint32_t EXTICR2;
            volatile uint32_t EXTICR3;
            volatile uint32_t EXTICR4;
        };
        volatile uint32_t EXTICR[4]; /* Allows array access: EXTICR[line / 4] */
    };
    uint32_t RESERVED0;
    volatile uint32_t MAPR2;
} AFIO_TypeDef_t;

/* General Purpose I/O (GPIO) Register Map */
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef_t;

/* External Interrupt/Event Controller (EXTI) Register Map */
typedef struct {
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_TypeDef_t;
/*flash interface resiger */
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t FLASH_OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t Reserved;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef_t;
/*SysTick interface register*/
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef_t;
/*USART interface register */
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef_t;
/*bxCAN1 interface register */
typedef struct {
    volatile uint32_t MCR;
    volatile uint32_t MSR;
    volatile uint32_t TSR;
    volatile uint32_t RF0R;
    volatile uint32_t RF1R;
    volatile uint32_t IER;
    volatile uint32_t ESR;
    volatile uint32_t BTR;
    volatile uint32_t DUMMY1[88];
    volatile uint32_t TI0R;
    volatile uint32_t TDT0R;
    volatile uint32_t TDL0R;
    volatile uint32_t TDH0R;
    volatile uint32_t TI1R;
    volatile uint32_t TDT1R;
    volatile uint32_t TDL1R;
    volatile uint32_t TDH1R;
    volatile uint32_t TI2R;
    volatile uint32_t TDT2R;
    volatile uint32_t TDL2R;
    volatile uint32_t TDH2R;
    volatile uint32_t RI0R;
    volatile uint32_t RDT0R;
    volatile uint32_t RDL0R;
    volatile uint32_t RDH0R;
    volatile uint32_t RI1R;
    volatile uint32_t RDT1R;
    volatile uint32_t RDL1R;
    volatile uint32_t RDH1R;
    volatile uint32_t DUMMY2[12];
    volatile uint32_t FMR;
    volatile uint32_t FM1R;
    volatile uint32_t DUMMY3;
    volatile uint32_t FS1R;
    volatile uint32_t DUMMY4;
    volatile uint32_t FFA1R;
    volatile uint32_t DUMMY5;
    volatile uint32_t FA1R;
    volatile uint32_t DUMM6[8];
    volatile uint32_t F0R1;
    volatile uint32_t F0R2;
    volatile uint32_t F1R1;
    volatile uint32_t F1R2;
} bxCAN1_Typedef_t;

/* ==================================================================== */
/* Peripheral Instances                                                 */
/* ==================================================================== */
#define RCC ((volatile RCC_TypeDef_t *)(RCC_BASE))

#define GPIOA ((volatile GPIO_TypeDef_t *)(GPIOA_BASE))
#define GPIOB ((volatile GPIO_TypeDef_t *)(GPIOB_BASE))
#define GPIOC ((volatile GPIO_TypeDef_t *)(GPIOC_BASE))
#define GPIOD ((volatile GPIO_TypeDef_t *)(GPIOD_BASE))
#define GPIOE ((volatile GPIO_TypeDef_t *)(GPIOE_BASE))

#define AFIO ((volatile AFIO_TypeDef_t *)(AFIO_BASE))
#define EXTI ((volatile EXTI_TypeDef_t *)(EXTI_BASE))

#define FLASH ((volatile FLASH_TypeDef_t *)(FLASH_R_BASE))

#define STK ((volatile SysTick_TypeDef_t *)(SysTick_BASE))

#define USART1 ((volatile USART_TypeDef_t *)(USART1_BASE))
#define USART2 ((volatile USART_TypeDef_t *)(USART2_BASE))
#define USART3 ((volatile USART_TypeDef_t *)(USART3_BASE))
#define USART4 ((volatile USART_TypeDef_t *)(USART4_BASE))
#define USART5 ((volatile USART_TypeDef_t *)(USART5_BASE))

#define CAN1 ((volatile bxCAN1_TypeDef_t *)(bxCAN1_BASE))
/* ==================================================================== */
/* Interrupt Vector Table (IVT) Positions for EXTI                      */
/* ==================================================================== */
#define EXTI0_IRQ 6
#define EXTI1_IRQ 7
#define EXTI2_IRQ 8
#define EXTI3_IRQ 9
#define EXTI4_IRQ 10
#define EXTI5_IRQ 23
#define EXTI6_IRQ 23
#define EXTI7_IRQ 23
#define EXTI8_IRQ 23
#define EXTI9_IRQ 23
#define EXTI10_IRQ 40
#define EXTI11_IRQ 40
#define EXTI12_IRQ 40
#define EXTI13_IRQ 40
#define EXTI14_IRQ 40
#define EXTI15_IRQ 40
/*interupt vector table for bxCAN1 */
#define CAN1_TX 19
#define CAN1_RX0 20
#define CAN1_RX1 21
#define CAN1_SCE 22
#endif /* STM32F103XX_H_ */
