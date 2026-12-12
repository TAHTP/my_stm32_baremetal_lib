/**
 * @file      stm32f103_gpio_driver.h
 * @brief     Header of GPIO driver
 * @author    tuan anh
 * @copyright BSD-3-Clause
 *
 * This module
 */
#ifndef STM32F103_GPIO_DRIVER_
#define STM32F103_GPIO_DRIVER_

//=====================================
// INCLUDE
//=======================================
#include "stm32f103xx.h"
#include <stdint.h>

//=============================================
// User type definition structures
//=============================================
typedef struct {
    uint16_t GPIO_PinNumber;
    uint8_t MODE;
    uint8_t GPIO_Output_Speed;
} GPIO_PinConfig_t;
//===============================================
//  Macros Configuration
//================================================

/*pin_number  definition */
#define GPIO_PIN_0 ((uint16_t)0x0001U)
#define GPIO_PIN_1 ((uint16_t)0x0002U)
#define GPIO_PIN_2 ((uint16_t)0x0004U)
#define GPIO_PIN_3 ((uint16_t)0x0008U)
#define GPIO_PIN_4 ((uint16_t)0x0010U)
#define GPIO_PIN_5 ((uint16_t)0x0020U)
#define GPIO_PIN_6 ((uint16_t)0x0040U)
#define GPIO_PIN_7 ((uint16_t)0x0080U)
#define GPIO_PIN_8 ((uint16_t)0x0100U)
#define GPIO_PIN_9 ((uint16_t)0x0200U)
#define GPIO_PIN_10 ((uint16_t)0x0400U)
#define GPIO_PIN_11 ((uint16_t)0x0800U)
#define GPIO_PIN_12 ((uint16_t)0x1000U)
#define GPIO_PIN_13 ((uint16_t)0x2000U)
#define GPIO_PIN_14 ((uint16_t)0x4000U)
#define GPIO_PIN_15 ((uint16_t)0x8000U)
#define GPIO_PIN_ALL ((uint16_t)0xFFFFU)
/*Mode definition */
/*	@ref GPIO_MODE_define
                0: Analog mode
                1: Floating input (reset state)
                2: Input with pull-up
                3:  Input with  pull-down
                4: General purpose output push-pull
                5: General purpose output Open-drain
                6: Alternate function output Push-pull
                7: Alternate function output Open-drain
                8: Alternate function INPUT
 */
/* in input mode CNF */

#define GPIO_MODE_ANALOG 0x00000000U
#define GPIO_MODE_INPUT_FLO 0x00000001U
#define GPIO_MODE_INPUT_PU 0x00000002U
#define GPIO_MODE_INPUT_PD 0x00000003U

/*in output mode CNF */
#define GPIO_MODE_OUT_PP 0x00000004U
#define GPIO_MODE_OUT_OD 0x00000005U
#define GPIO_MODE_OUT_AF_PP 0x00000006U
#define GPIO_MODE_OUT_AF_OD 0x00000007U

#define GPIO_MODE_AF_INPUT 0x00000008U
/*	@ref GPIO_SPEED_define
                01: Output mode, max speed 10 MHz.
                10: Output mode, max speed 2 MHz.
                11: Output mode, max speed 50 MHz.
 */
/*MODE speed output */
#define GPIO_SPEED_10 0x00000001U
#define GPIO_SPEED_2 0x00000002U
#define GPIO_SPEED_50 0x00000003U

/*	@ref GPIO_PIN_OUTPUT_defines
 */
#define GPIO_PIN_SET 1
#define GPIO_PIN_RESET 0

/*	@ref GPIO_Return_defines
 */
#define OK 1
#define ERROR 0

//========================================
// API supported by MCAL GPIO driver
//========================================

void MCAL_GPIO_Init(volatile GPIO_TypeDef_t *GPIOx,
                    GPIO_PinConfig_t *PinConfig);
void MCAL_GPIO_DeInit(volatile GPIO_TypeDef_t *GPIOx);

// READ  APIs
uint8_t MCAL_GPIO_ReadPin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber);
uint16_t MCAL_GPIO_ReadPort(volatile GPIO_TypeDef_t *GPIOx);

// WRITE  APIs
void MCAL_GPIO_WritePort(volatile GPIO_TypeDef_t *GPIOx, uint16_t Value);
void MCAL_GPIO_WritePin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber,
                        uint8_t Value);

void MCAL_GPIO_TogglePin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber);
uint8_t MCAL_GPIO_LockPin(volatile GPIO_TypeDef_t *GPIOx, uint16_t PinNumber);
#endif
