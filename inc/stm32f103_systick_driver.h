/**
 * @file      stm32f103_systick_driver.h
 * @brief     Header of systick
 * @author    tuan anh
 * @copyright BSD-3-Clause
 *
 */
#ifndef STM32F103_SYSTICK_DRIVER_H_
#define STM32F103_SYSTICK_DRIVER_H_
#include "stm32f103xx.h"

void MCAL_SysTick_Init(void);
void MCAL_SysTick_DelayMs(uint32_t delay_ms);

#endif /* STM32F103_SysTick_Driver_H_ */
