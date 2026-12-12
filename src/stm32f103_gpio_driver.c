#include "stm32f103_gpio_driver.h"
#include "stm32f103xx.h"
#include <stddef.h>
#include <stdint.h>

uint8_t Get_CRLH_Position(uint16_t PinNumber) {
    switch (PinNumber) {
    case GPIO_PIN_0:
        return 0;
    case GPIO_PIN_1:
        return 4;
    case GPIO_PIN_2:
        return 8;
    case GPIO_PIN_3:
        return 12;
    case GPIO_PIN_4:
        return 16;
    case GPIO_PIN_5:
        return 20;
    case GPIO_PIN_6:
        return 24;
    case GPIO_PIN_7:
        return 28;
    case GPIO_PIN_8:
        return 0;
    case GPIO_PIN_9:
        return 4;
    case GPIO_PIN_10:
        return 8;
    case GPIO_PIN_11:
        return 12;
    case GPIO_PIN_12:
        return 16;
    case GPIO_PIN_13:
        return 20;
    case GPIO_PIN_14:
        return 24;
    case GPIO_PIN_15:
        return 28;
    default:
        break;
    }
    return 0;
}

void MCAL_GPIO_Init(volatile GPIO_TypeDef_t *GPIOx,
                    GPIO_PinConfig_t *PinConfig) {
    volatile uint32_t *configregister = NULL;

    /* Determine CRL or CRH register */
    configregister = (PinConfig->GPIO_PinNumber < GPIO_PIN_8) ? &(GPIOx->CRL)
                                                              : &(GPIOx->CRH);

    /* Clear corresponding 4 bits */
    *configregister &= ~(0xFU << Get_CRLH_Position(PinConfig->GPIO_PinNumber));

    uint32_t CNF_MODE = 0;
    if ((PinConfig->MODE == GPIO_MODE_OUT_AF_OD) ||
        (PinConfig->MODE == GPIO_MODE_OUT_AF_PP) ||
        (PinConfig->MODE == GPIO_MODE_OUT_OD) ||
        (PinConfig->MODE == GPIO_MODE_OUT_PP)) {

        CNF_MODE =
            ((((PinConfig->MODE - 4) << 2) | (PinConfig->GPIO_Output_Speed)) &
             0x0FU);
        *configregister |=
            (CNF_MODE << Get_CRLH_Position(PinConfig->GPIO_PinNumber));
    } else {
        switch (PinConfig->MODE) {
        case GPIO_MODE_ANALOG:
            CNF_MODE = 0x00U;
            break;
        case GPIO_MODE_INPUT_FLO:
        case GPIO_MODE_AF_INPUT:
            CNF_MODE = 0x04U;
            break;
        case GPIO_MODE_INPUT_PU:
        case GPIO_MODE_INPUT_PD:
            CNF_MODE = 0x08U;
            break;
        default:
            break;
        }
        *configregister |=
            (CNF_MODE << Get_CRLH_Position(PinConfig->GPIO_PinNumber));
    }

    /* Configure Pull-up / Pull-down using ODR register */
    if (PinConfig->MODE == GPIO_MODE_INPUT_PD) {
        GPIOx->ODR &= ~(PinConfig->GPIO_PinNumber);
    } else if (PinConfig->MODE == GPIO_MODE_INPUT_PU) {
        GPIOx->ODR |= (PinConfig->GPIO_PinNumber);
    }
}

void MCAL_GPIO_DeInit(volatile GPIO_TypeDef_t *GPIOx) {
    if (GPIOx == GPIOA) {
        RCC->APB2RSTR |= (1U << 2U);
        RCC->APB2RSTR &= ~(1U << 2U);
    } else if (GPIOx == GPIOB) {
        RCC->APB2RSTR |= (1U << 3U);
        RCC->APB2RSTR &= ~(1U << 3U);
    } else if (GPIOx == GPIOC) {
        RCC->APB2RSTR |= (1U << 4U);
        RCC->APB2RSTR &= ~(1U << 4U);
    } else if (GPIOx == GPIOD) {
        RCC->APB2RSTR |= (1U << 5U);
        RCC->APB2RSTR &= ~(1U << 5U);
    }
}

uint8_t MCAL_GPIO_ReadPin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber) {
    return ((GPIOx->IDR & PinNumber) != 0U) ? OK : ERROR;
}

uint16_t MCAL_GPIO_ReadPort(volatile GPIO_TypeDef_t *GPIOx)

{
    return (uint16_t)GPIOx->IDR;
}

void MCAL_GPIO_WritePort(volatile GPIO_TypeDef_t *GPIOx, uint16_t Value) {
    GPIOx->ODR = Value;
}

void MCAL_GPIO_WritePin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber,
                        uint8_t Value) {
    if (Value == GPIO_PIN_SET) {
        GPIOx->BSRR = (uint32_t)PinNumber;
    } else {
        GPIOx->BRR = (uint32_t)PinNumber;
    }
}

void MCAL_GPIO_TogglePin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber) {
    GPIOx->ODR ^= PinNumber;
}

uint8_t MCAL_GPIO_LockPin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber) {
    volatile uint32_t temp = 0;

    GPIOx->LCKR = PinNumber | (1UL << 16U);
    GPIOx->LCKR = PinNumber;
    GPIOx->LCKR = PinNumber | (1UL << 16U);

    temp = GPIOx->LCKR; /* Read operation required by sequence */
    (void)temp;

    if ((GPIOx->LCKR & (1UL << 16U)) != 0U) {
        return OK;
    }
    return ERROR;
}
