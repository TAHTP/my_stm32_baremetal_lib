/**
 * @file      stm32f103_USART_driver.h
 * @brief     Header of USART driver for STM32F103
 * @author    tuan anh
 */

#ifndef STM32F103_USART_DRIVER_H_
#define STM32F103_USART_DRIVER_H_

#include "stm32f103xx.h"
#include <stdint.h>

/* ==================================================================== */
/* Configuration Structure                                              */
/* ==================================================================== */
typedef struct {
    uint8_t USART_Mode;      // Specifies TX/RX Mode. @ref UART_Mode_define
    uint32_t BaudRate;       // Configures baud rate. @ref UART_BaudRate_define
    uint16_t Payload_Length; // Data length (8B or 9B - bit 12). @ref
                             // UART_Payload_Length_define
    uint16_t Parity;     // Parity mode (bits 9, 10). @ref UART_Parity_define
    uint16_t StopBits;   // Stop bits (bits 12, 13). @ref UART_StopBits_define
    uint16_t HwFlowCtl;  // Hardware flow control (bits 8, 9). @ref
                         // UART_HwFlowCtl_define
    uint16_t IRQ_Enable; // Interrupt enable mask. @ref UART_IRQ_Enable_define
    void (*P_IRQ_CallBack)(void); // Callback function pointer when IRQ occurs
} USART_Config_t;

/* ==================================================================== */
/* Reference Macros                                                     */
/* ==================================================================== */

// @ref UART_Mode_define
#define UART_MODE_RX ((uint32_t)(1 << 2)) // RE = 1
#define UART_MODE_TX ((uint32_t)(1 << 3)) // TE = 1
#define UART_MODE_TX_RX ((uint32_t)((1 << 2) | (1 << 3)))

// @ref UART_BaudRate_define
#define UART_BaudRate_2400 2400
#define UART_BaudRate_9600 9600
#define UART_BaudRate_19200 19200
#define UART_BaudRate_57600 57600
#define UART_BaudRate_115200 115200
#define UART_BaudRate_230400 230400
#define UART_BaudRate_460800 460800
#define UART_BaudRate_921600 921600
#define UART_BaudRate_2250000 2250000
#define UART_BaudRate_4500000 4500000

// @ref UART_Payload_Length_define
#define UART_Payload_Length_8B ((uint32_t)0)
#define UART_Payload_Length_9B ((uint32_t)(1 << 12))

// @ref UART_Parity_define
#define UART_Parity_NONE ((uint32_t)0)
#define UART_Parity_EVEN ((uint32_t)(1 << 10))
#define UART_Parity_ODD ((uint32_t)((1 << 10) | (1 << 9)))

// @ref UART_StopBits_define
#define UART_StopBits_half ((uint32_t)(1 << 12))
#define UART_StopBits_1 ((uint32_t)0)
#define UART_StopBits_1_half ((uint32_t)(3 << 12))
#define UART_StopBits_2 ((uint32_t)(2 << 12))

// @ref UART_HwFlowCtl_define
#define UART_HwFlowCtl_NONE ((uint32_t)0)
#define UART_HwFlowCtl_RTS ((uint32_t)(1 << 8))
#define UART_HwFlowCtl_CTS ((uint32_t)(1 << 9))
#define UART_HwFlowCtl_RTS_CTS ((uint32_t)((1 << 8) | (1 << 9)))

// @ref UART_IRQ_Enable_define
#define UART_IRQ_Enable_NONE ((uint32_t)0)
#define UART_IRQ_Enable_TXE ((uint32_t)(1 << 7)) // Transmit data register empty
#define UART_IRQ_Enable_TC ((uint32_t)(1 << 6))  // Transmission complete
#define UART_IRQ_Enable_RXNEIE                                                 \
    ((uint32_t)(1 << 5)) // Received data ready to be read & Overrun error
                         // detected
#define UART_IRQ_Enable_PE ((uint32_t)(1 << 8)) // Parity error

/* ==================================================================== */
/* BaudRate Calculation Macros                                          */
/* ==================================================================== */
#define USARTDIV(_PCLK_, _BAUD_) ((uint32_t)((_PCLK_) * 25 / (4 * (_BAUD_))))
#define Mantissa(_PCLK_, _BAUD_) ((uint32_t)(USARTDIV(_PCLK_, _BAUD_) / 100))
#define DIV_Fraction(_PCLK_, _BAUD_)                                           \
    ((uint32_t)(((USARTDIV(_PCLK_, _BAUD_) % 100) * 4) / 25))
#define UART_BRR_Register(_PCLK_, _BAUD_)                                      \
    (((Mantissa(_PCLK_, _BAUD_)) << 4) |                                       \
     ((DIV_Fraction(_PCLK_, _BAUD_)) & 0x000F))

/* ==================================================================== */
/* APIs Supported by "MCAL USART DRIVER"                                */
/* ==================================================================== */
void MCAL_UART_Init(USART_TypeDef_t *USARTx, USART_Config_t *UART_config);
void MCAL_UART_DeInit(USART_TypeDef_t *USARTx);
void MCAL_UART_GPIO_Set_Pins(USART_TypeDef_t *USARTx);
void MCAL_UART_SendData(USART_TypeDef_t *USARTx, uint8_t *pTxBuffer);
void MCAL_UART_ReceiveData(USART_TypeDef_t *USARTx, uint8_t *pRxBuffer);
void MCAL_UART_WAIT_TC(USART_TypeDef_t *USARTx);

#endif /* STM32F103_USART_DRIVER_H_ */
