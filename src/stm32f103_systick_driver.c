#include "stm32f103_systick_driver.h"
#include "stm32f103xx.h"
#include <stdint.h>

/* we need volatile so compiler does not optimize this variable
 * static to make it private to this file and keep value in memory
 */
static volatile uint32_t ms_tick = 0;

/* init systick timer 1ms timebase */
void MCAL_SysTick_Init(void) {
    STK->CTRL &= ~(1 << 0); /* disable counter before config */
    STK->CTRL &= ~(1 << 2); /* select clock source AHB/8 (9MHz) */
    STK->LOAD = 9000 - 1;   /* 9000 ticks = 1ms at 9MHz */
    STK->VAL = 0;           /* clear current value and countflag */
    STK->CTRL |= 1 << 1;    /* enable systick interrupt */
    STK->CTRL |= 1 << 0;    /* enable counter */
}

/* delay ms using delta time to avoid overflow issue */
void MCAL_SysTick_DelayMs(uint32_t delay_ms) {
    uint32_t start = ms_tick;
    while (ms_tick - start < delay_ms) {
        /* wait for target time */
    }
}

/* get current tick for non-blocking timeout check */
uint32_t MCAL_SysTick_GetTick(void) { return ms_tick; }

/* systick isr, called every 1ms */
void SysTick_Handler(void) { ms_tick++; }
