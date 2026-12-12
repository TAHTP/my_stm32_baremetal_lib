#include "stm32f103_RCC_driver.h"
#include "stm32f103xx.h"

void MCAL_RCC_InitSysClock_72MHz() {
    /* Sequence to initialize System Clock to 72MHz:
     * 1. Enable HSE (8MHz crystal), wait for HSERDY, and enable CSS.
     * 2. Configure Flash: 2 Wait States (48MHz < SYSCLK <= 72MHz) & Prefetch
     * Buffer enabled.
     * 3. Configure Bus Prescalers (AHB div 1, APB1 div 2 -> 36MHz, APB2 div 1,
     * ADC div 6).
     * 4. Configure PLL: Source = HSE, Multiplier = x9 (8MHz * 9 = 72MHz).
     * 5. Enable PLL and wait for PLLRDY.
     * 6. Switch System Clock to PLL (SW = 0b10) and wait for confirmation (SWS
     * = 0b10).
     */

    /* 1. HSE & CSS */
    RCC->CR |= 1 << 16;
    while ((RCC->CR & (1 << 17)) == 0)
        ;
    RCC->CR |= 1 << 19;

    /* 2. Flash Configuration */
    FLASH->ACR &= ~(0b111 << 0);
    FLASH->ACR |= (0b010 << 0);
    FLASH->ACR |= (1 << 4);

    /* 3 & 4. Bus Prescalers & PLL Configuration */
    RCC->CFGR &= ~(0xF << 4);
    RCC->CFGR &= ~(0b111 << 8);
    RCC->CFGR |= (0b100 << 8);
    RCC->CFGR &= ~(0b111 << 11);
    RCC->CFGR &= ~(0b11 << 14);
    RCC->CFGR |= (0b10 << 14);
    RCC->CFGR |= 1 << 16;
    RCC->CFGR &= ~(0xF << 18);
    RCC->CFGR |= (0b0111 << 18);

    /* 5. Enable PLL */
    RCC->CR |= 1 << 24;
    while ((RCC->CR & (1 << 25)) == 0)
        ;

    /* 6. Switch System Clock to PLL */
    RCC->CFGR &= ~(0b11 << 0);
    RCC->CFGR |= (0b10 << 0);
    while ((RCC->CFGR & (0b11 << 2)) != (0b10 << 2))
        ;
}
