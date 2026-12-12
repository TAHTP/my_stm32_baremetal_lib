/**
 * @file      stm32f103_RCC_driver.h
 * @brief     Header of
 * @author    tuan anh
 * @copyright BSD-3-Clause
 */

#ifndef STM32F103_RCC_DRIVER_H_
#define STM32F103_RCC_DRIVER_H_

#include "stm32f103xx.h"
#include <stdint.h>

#define HSE_Clock ((uint32_t)8000000)
#define HSI_RC_Clk ((uint32_t)8000000)

void MCAL_RCC_InitSysClock_72MHz(void);

uint32_t MCAL_RCC_GetSYS_CLCKFreq(void);
uint32_t MCAL_RCC_GetHCLKFreq(void);
uint32_t MCAL_RCC_GetPCLK1Freq(void);
uint32_t MCAL_RCC_GetPCLK2Freq(void);

#endif
