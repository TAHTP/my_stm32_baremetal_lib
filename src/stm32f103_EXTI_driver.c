/**
 * @file      stm32f103_EXTI_driver.c
 * @brief     Implementation of MCAL EXTI driver for STM32F103
 * @author    tuan anh
 * @copyright BSD-3-Clause
 *
 */

#include "stm32f103_EXTI_driver.h"
#include "stm32f103_gpio_driver.h"
#include "stm32f103xx.h"
#include <stddef.h>
#include <stdint.h>

/* Global array of callback pointers for EXTI lines 0 to 15 */
void (*GP_IRQ_CallBack[16])(void) = {NULL};

/**
 * @brief  Initializes EXTI line configuration and enables corresponding IRQ
 * @param  EXTI_ConFig: Pointer to EXTI configuration structure
 * @retval None
 */
void MCAL_EXTI_GPIO_Init(EXTI_PinConfig_t *EXTI_ConFig) {
    /* ==================================================================== */
    /* 1. AFIO ROUTING CONFIGURATION                                        */
    /* ==================================================================== */

    /* Enable AFIO clock in RCC APB2ENR register (Bit 0) */
    RCC->APB2ENR |= (1UL << 0);

    /* Identify Port selection code: GPIOA=0, GPIOB=1, GPIOC=2, GPIOD=3 */
    uint8_t Port_Code = 0;
    if (EXTI_ConFig->EXTI_PIN.GPIO_Port == GPIOA) {
        Port_Code = 0;
    } else if (EXTI_ConFig->EXTI_PIN.GPIO_Port == GPIOB) {
        Port_Code = 1;
    } else if (EXTI_ConFig->EXTI_PIN.GPIO_Port == GPIOC) {
        Port_Code = 2;
    } else if (EXTI_ConFig->EXTI_PIN.GPIO_Port == GPIOD) {
        Port_Code = 3;
    }

    /* Configure AFIO EXTICR register according to pin number */
    switch (EXTI_ConFig->EXTI_PIN.EXTI_InputLineNumber) {
    /* EXTICR1: EXTI Lines 0 to 3 */
    case 0:
        AFIO->EXTICR1 &= ~(0xFU << 0);
        AFIO->EXTICR1 |= (Port_Code << 0);
        break;
    case 1:
        AFIO->EXTICR1 &= ~(0xFU << 4);
        AFIO->EXTICR1 |= (Port_Code << 4);
        break;
    case 2:
        AFIO->EXTICR1 &= ~(0xFU << 8);
        AFIO->EXTICR1 |= (Port_Code << 8);
        break;
    case 3:
        AFIO->EXTICR1 &= ~(0xFU << 12);
        AFIO->EXTICR1 |= (Port_Code << 12);
        break;

    /* EXTICR2: EXTI Lines 4 to 7 */
    case 4:
        AFIO->EXTICR2 &= ~(0xFU << 0);
        AFIO->EXTICR2 |= (Port_Code << 0);
        break;
    case 5:
        AFIO->EXTICR2 &= ~(0xFU << 4);
        AFIO->EXTICR2 |= (Port_Code << 4);
        break;
    case 6:
        AFIO->EXTICR2 &= ~(0xFU << 8);
        AFIO->EXTICR2 |= (Port_Code << 8);
        break;
    case 7:
        AFIO->EXTICR2 &= ~(0xFU << 12);
        AFIO->EXTICR2 |= (Port_Code << 12);
        break;

    /* EXTICR3: EXTI Lines 8 to 11 */
    case 8:
        AFIO->EXTICR3 &= ~(0xFU << 0);
        AFIO->EXTICR3 |= (Port_Code << 0);
        break;
    case 9:
        AFIO->EXTICR3 &= ~(0xFU << 4);
        AFIO->EXTICR3 |= (Port_Code << 4);
        break;
    case 10:
        AFIO->EXTICR3 &= ~(0xFU << 8);
        AFIO->EXTICR3 |= (Port_Code << 8);
        break;
    case 11:
        AFIO->EXTICR3 &= ~(0xFU << 12);
        AFIO->EXTICR3 |= (Port_Code << 12);
        break;

    /* EXTICR4: EXTI Lines 12 to 15 */
    case 12:
        AFIO->EXTICR4 &= ~(0xFU << 0);
        AFIO->EXTICR4 |= (Port_Code << 0);
        break;
    case 13:
        AFIO->EXTICR4 &= ~(0xFU << 4);
        AFIO->EXTICR4 |= (Port_Code << 4);
        break;
    case 14:
        AFIO->EXTICR4 &= ~(0xFU << 8);
        AFIO->EXTICR4 |= (Port_Code << 8);
        break;
    case 15:
        AFIO->EXTICR4 &= ~(0xFU << 12);
        AFIO->EXTICR4 |= (Port_Code << 12);
        break;
    default:
        break;
    }

    /* ==================================================================== */
    /* 2. EXTI TRIGGER AND MASK CONFIGURATION                               */
    /* ==================================================================== */

    /* Configure Interrupt Mask Register (IMR) */
    EXTI->IMR |= EXTI_ConFig->EXTI_PIN.GPIO_PIN;

    /* Clear existing trigger settings to prevent unintended configurations */
    EXTI->RTSR &= ~(EXTI_ConFig->EXTI_PIN.GPIO_PIN);
    EXTI->FTSR &= ~(EXTI_ConFig->EXTI_PIN.GPIO_PIN);

    switch (EXTI_ConFig->Trigger_Case) {
    case EXTI_Trigger_RISING:
        EXTI->RTSR |= EXTI_ConFig->EXTI_PIN.GPIO_PIN;
        break;
    case EXTI_Trigger_FALLING:
        EXTI->FTSR |= EXTI_ConFig->EXTI_PIN.GPIO_PIN;
        break;
    case EXTI_Trigger_RisingAndFalling:
        EXTI->RTSR |= EXTI_ConFig->EXTI_PIN.GPIO_PIN;
        EXTI->FTSR |= EXTI_ConFig->EXTI_PIN.GPIO_PIN;
        break;
    default:
        break;
    }

    /* ==================================================================== */
    /* 3. NVIC CONFIGURATION                                                */
    /* ==================================================================== */

    if (EXTI_ConFig->EXTI_PIN.IVT_IRQ_Number <= 31) {
        NVIC_ISER0 = 1UL << EXTI_ConFig->EXTI_PIN.IVT_IRQ_Number;
    } else if (EXTI_ConFig->EXTI_PIN.IVT_IRQ_Number >= 32 &&
               EXTI_ConFig->EXTI_PIN.IVT_IRQ_Number <= 63) {
        NVIC_ISER1 = 1UL << (EXTI_ConFig->EXTI_PIN.IVT_IRQ_Number - 32U);
    }

    /* Save user IRQ callback address */
    GP_IRQ_CallBack[EXTI_ConFig->EXTI_PIN.EXTI_InputLineNumber] =
        EXTI_ConFig->P_IRQ_CallBack;
}

/**
 * @brief  De-initializes EXTI registers and resets corresponding NVIC IRQs
 * @retval None
 */
void MCAL_EXTI_GPIO_DeInit(void) {
    /* 1. Disable EXTI-related NVIC IRQ channels via ICER registers */
    NVIC_ICER0 = (1UL << EXTI0_IRQ);
    NVIC_ICER0 = (1UL << EXTI1_IRQ);
    NVIC_ICER0 = (1UL << EXTI2_IRQ);
    NVIC_ICER0 = (1UL << EXTI3_IRQ);
    NVIC_ICER0 = (1UL << EXTI4_IRQ);
    NVIC_ICER0 = (1UL << EXTI5_IRQ); /* Handles grouped Lines 5 to 9 */
    NVIC_ICER1 =
        (1UL << (EXTI10_IRQ - 32U)); /* Handles grouped Lines 10 to 15 */

    /* 2. Reset EXTI registers to default state */
    EXTI->IMR = 0x00000000;
    EXTI->EMR = 0x00000000;
    EXTI->RTSR = 0x00000000;
    EXTI->FTSR = 0x00000000;
    EXTI->SWIER = 0x00000000;

    /* 3. Clear all pending interrupt flags (rc_w1: write 1 to clear) */
    EXTI->PR = 0x0007FFFF;

    /* 4. Reset all callback pointers */
    for (uint8_t i = 0; i < 16; i++) {
        GP_IRQ_CallBack[i] = NULL;
    }
}

/**
 * @brief  Updates EXTI line parameters dynamically
 * @param  EXTI_Config: Pointer to EXTI configuration structure
 * @retval None
 */
void MCAL_EXTI_GPIO_Update(EXTI_PinConfig_t *EXTI_Config) {
    MCAL_EXTI_GPIO_Init(EXTI_Config);
}

/* ==================================================================== */
/* ISR HANDLERS                                                         */
/* ==================================================================== */

void EXTI0_IRQHandler(void) {
    /* Write 1 to clear pending flag */
    EXTI->PR = (1UL << 0);
    if (GP_IRQ_CallBack[0] != NULL) {
        GP_IRQ_CallBack[0]();
    }
}

void EXTI1_IRQHandler(void) {
    /* Write 1 to clear pending flag */
    EXTI->PR = (1UL << 1);
    if (GP_IRQ_CallBack[1] != NULL) {
        GP_IRQ_CallBack[1]();
    }
}

void EXTI2_IRQHandler(void) {
    /* Write 1 to clear pending flag */
    EXTI->PR = (1UL << 2);
    if (GP_IRQ_CallBack[2] != NULL) {
        GP_IRQ_CallBack[2]();
    }
}

void EXTI3_IRQHandler(void) {
    /* Write 1 to clear pending flag */
    EXTI->PR = (1UL << 3);
    if (GP_IRQ_CallBack[3] != NULL) {
        GP_IRQ_CallBack[3]();
    }
}

void EXTI4_IRQHandler(void) {
    /* Write 1 to clear pending flag */
    EXTI->PR = (1UL << 4);
    if (GP_IRQ_CallBack[4] != NULL) {
        GP_IRQ_CallBack[4]();
    }
}

void EXTI9_5_IRQHandler(void) {
    for (uint8_t i = 5; i < 10; i++) {
        if ((EXTI->PR & (1UL << i)) != 0) {
            /* Clear pending flag before servicing callback */
            EXTI->PR = (1UL << i);
            if (GP_IRQ_CallBack[i] != NULL) {
                GP_IRQ_CallBack[i]();
            }
        }
    }
}

void EXTI15_10_IRQHandler(void) {
    for (uint8_t i = 10; i < 16; i++) {
        if ((EXTI->PR & (1UL << i)) != 0) {
            /* Clear pending flag before servicing callback */
            EXTI->PR = (1UL << i);
            if (GP_IRQ_CallBack[i] != NULL) {
                GP_IRQ_CallBack[i]();
            }
        }
    }
}
