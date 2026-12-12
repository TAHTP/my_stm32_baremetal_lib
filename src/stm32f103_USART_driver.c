#include "stm32f103_USART_driver.h"
#include "stm32f103_gpio_driver.h"
#include "stm32f103xx.h"
#include <stddef.h>
#include <stdint.h>

void (*UART_IRQ_CallBack[3])(void) = {NULL};

void MCAL_UART_Init(USART_TypeDef_t *USARTx, USART_Config_t *UART_config) {
    USARTx->CR1 |= 1 << 13;
    USARTx->CR1 |= UART_config->USART_Mode;
    USARTx->CR1 |= UART_config->IRQ_Enable;
    USARTx->CR1 |= UART_config->Parity;
    USARTx->CR1 |= UART_config->Payload_Length;
    USARTx->CR2 |= UART_config->StopBits;
    if (USARTx == USART1) {
        USARTx->BRR = UART_BRR_Register(72000000, UART_config->BaudRate);
    } else {
        USARTx->BRR = UART_BRR_Register(36000000, UART_config->BaudRate);
    }
    USARTx->CR3 |= UART_config->HwFlowCtl;
    if (USARTx == USART1) {
        UART_IRQ_CallBack[0] = UART_config->P_IRQ_CallBack;
    } else if (USARTx == USART2) {
        UART_IRQ_CallBack[1] = UART_config->P_IRQ_CallBack;
    } else if (USARTx == USART3) {
        UART_IRQ_CallBack[2] = UART_config->P_IRQ_CallBack;
    }
}
void USART1_IRQHandler(void) {
    if (UART_IRQ_CallBack[0] != NULL) {
        UART_IRQ_CallBack[0]();
    }
}
void USART2_IRQHandler(void) {
    if (UART_IRQ_CallBack[1] != NULL) {
        UART_IRQ_CallBack[1]();
    }
}
void USART3_IRQHandler(void) {
    if (UART_IRQ_CallBack[2] != NULL) {
        UART_IRQ_CallBack[2]();
    }
}

void MCAL_UART_DeInit(USART_TypeDef_t *USARTx) {
    if (USARTx == USART1) {
        RCC->APB2RSTR |= 1UL << 14;
        RCC->APB2RSTR &= ~(1UL << 14);
    } else if (USARTx == USART2) {
        RCC->APB1RSTR |= 1UL << 17;
        RCC->APB1RSTR &= ~(1UL << 17);
    } else if (USARTx == USART3) {
        RCC->APB1RSTR |= 1UL << 18;
        RCC->APB1RSTR &= ~(1UL << 18);
    }
}

void MCAL_UART_GPIO_Set_Pins(USART_TypeDef_t *USARTx) {
    if (USARTx == USART1) {
        GPIO_PinConfig_t usart1_pin_tx;
        GPIO_PinConfig_t usart1_pin_rx;
        usart1_pin_tx.MODE = GPIO_MODE_OUT_AF_PP;
        usart1_pin_tx.GPIO_PinNumber = GPIO_PIN_9;
        usart1_pin_tx.GPIO_Output_Speed = GPIO_SPEED_2;
        usart1_pin_rx.MODE = GPIO_MODE_INPUT_PU;
        usart1_pin_rx.GPIO_PinNumber = GPIO_PIN_10;
        MCAL_GPIO_Init(GPIOA, &usart1_pin_rx);
        MCAL_GPIO_Init(GPIOA, &usart1_pin_tx);
    } else if (USARTx == USART2) {
        GPIO_PinConfig_t usart2_pin_tx;
        GPIO_PinConfig_t usart2_pin_rx;
        usart2_pin_tx.MODE = GPIO_MODE_OUT_AF_PP;
        usart2_pin_tx.GPIO_PinNumber = GPIO_PIN_2;
        usart2_pin_tx.GPIO_Output_Speed = GPIO_SPEED_2;
        usart2_pin_rx.MODE = GPIO_MODE_INPUT_PU;
        usart2_pin_rx.GPIO_PinNumber = GPIO_PIN_3;
        MCAL_GPIO_Init(GPIOA, &usart2_pin_tx);
        MCAL_GPIO_Init(GPIOA, &usart2_pin_rx);
        GPIO_PinConfig_t usart2_pin_RTS; // alternate function push pull
        GPIO_PinConfig_t usart2_pin_CTS; // input pullup
        if ((((USARTx->CR3 & (1 << 9)) != 0) &&
             ((USARTx->CR3 & (1 << 8)) != 0))) {
            usart2_pin_RTS.MODE = GPIO_MODE_OUT_AF_PP;
            usart2_pin_RTS.GPIO_PinNumber = GPIO_PIN_1;
            usart2_pin_RTS.GPIO_Output_Speed = GPIO_SPEED_2;
            usart2_pin_CTS.MODE = GPIO_MODE_INPUT_PU;
            usart2_pin_CTS.GPIO_PinNumber = GPIO_PIN_0;
            MCAL_GPIO_Init(GPIOA, &usart2_pin_RTS);
            MCAL_GPIO_Init(GPIOA, &usart2_pin_CTS);
        } else if ((USARTx->CR3 & (1 << 9)) != 0) {
            usart2_pin_RTS.MODE = GPIO_MODE_OUT_AF_PP;
            usart2_pin_RTS.GPIO_PinNumber = GPIO_PIN_1;
            usart2_pin_RTS.GPIO_Output_Speed = GPIO_SPEED_2;
            MCAL_GPIO_Init(GPIOA, &usart2_pin_RTS);
        } else if ((USARTx->CR3 & (1 << 8)) != 0) {
            usart2_pin_CTS.MODE = GPIO_MODE_INPUT_PU;
            usart2_pin_CTS.GPIO_PinNumber = GPIO_PIN_0;
            MCAL_GPIO_Init(GPIOA, &usart2_pin_CTS);
        }
    } else if (USARTx == USART3) {
        GPIO_PinConfig_t usart3_pin_tx;
        GPIO_PinConfig_t usart3_pin_rx;
        usart3_pin_tx.MODE = GPIO_MODE_OUT_AF_PP;
        usart3_pin_tx.GPIO_PinNumber = GPIO_PIN_10;
        usart3_pin_tx.GPIO_Output_Speed = GPIO_SPEED_2;
        usart3_pin_rx.MODE = GPIO_MODE_INPUT_PU;
        usart3_pin_rx.GPIO_PinNumber = GPIO_PIN_11;
        MCAL_GPIO_Init(GPIOB, &usart3_pin_tx);
        MCAL_GPIO_Init(GPIOB, &usart3_pin_rx);
        GPIO_PinConfig_t usart3_pin_RTS; // alternate function push pull
        GPIO_PinConfig_t usart3_pin_CTS; // input pullup
        if ((((USARTx->CR3 & (1 << 9)) != 0) &&
             ((USARTx->CR3 & (1 << 8)) != 0))) {
            usart3_pin_RTS.MODE = GPIO_MODE_OUT_AF_PP;
            usart3_pin_RTS.GPIO_PinNumber = GPIO_PIN_14;
            usart3_pin_RTS.GPIO_Output_Speed = GPIO_SPEED_2;
            usart3_pin_CTS.MODE = GPIO_MODE_INPUT_PU;
            usart3_pin_CTS.GPIO_PinNumber = GPIO_PIN_13;
            MCAL_GPIO_Init(GPIOB, &usart3_pin_RTS);
            MCAL_GPIO_Init(GPIOB, &usart3_pin_CTS);
        } else if ((USARTx->CR3 & (1 << 9)) != 0) {
            usart3_pin_RTS.MODE = GPIO_MODE_OUT_AF_PP;
            usart3_pin_RTS.GPIO_PinNumber = GPIO_PIN_14;
            usart3_pin_RTS.GPIO_Output_Speed = GPIO_SPEED_2;
            MCAL_GPIO_Init(GPIOB, &usart3_pin_RTS);
        } else if ((USARTx->CR3 & (1 << 8)) != 0) {
            usart3_pin_CTS.MODE = GPIO_MODE_INPUT_PU;
            usart3_pin_CTS.GPIO_PinNumber = GPIO_PIN_13;
            MCAL_GPIO_Init(GPIOB, &usart3_pin_CTS);
        }
    }
}

void MCAL_UART_SendData(USART_TypeDef_t *USARTx, uint8_t *pTxBuffer) {
    uint16_t cnt = 0;
    while (pTxBuffer[cnt] != '\0') {
        if ((USARTx->SR & (1 << 7)) != 0) {
            USARTx->DR = pTxBuffer[cnt++];
        }
    }
    MCAL_UART_WAIT_TC(USARTx);
}

void MCAL_UART_ReceiveData(USART_TypeDef_t *USARTx, uint8_t *pRxBuffer) {
    while ((USARTx->SR & (1 << 5)) == 0)
        ;
    *pRxBuffer = USARTx->DR;
}
void MCAL_UART_WAIT_TC(USART_TypeDef_t *USARTx) {
    while ((USARTx->SR & (1 << 6)) == 0)
        ;
}
