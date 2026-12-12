/*
 * main.c - STM32F103C8T6 Bare-metal Blinky Example
 *
 * Blinks LED on PC13 using GPIO driver.
 * Build: make
 * Flash: make flash (requires OpenOCD + ST-Link)
 */

#include "stm32f103_gpio_driver.h"
#include "stm32f103_RCC_driver.h"
#include "stm32f103xx.h"

#define LED_PORT   GPIOC
#define LED_PIN    GPIO_PIN_13

static void delay_ms(uint32_t ms) {
    /* Simple busy-wait delay (approximate) */
    for (uint32_t i = 0; i < ms * 8000UL; i++) {
        __asm__ volatile ("nop");
    }
}

int main(void) {
    /* 1. Enable GPIOC clock (APB2, IOPCEN bit = bit 4 in RCC_APB2ENR) */
    RCC->APB2ENR |= (1UL << 4);

    /* 2. Configure PC13 as output push-pull, max speed 2 MHz */
    GPIO_PinConfig_t led_cfg;
    led_cfg.GPIO_PinNumber   = LED_PIN;
    led_cfg.MODE             = GPIO_MODE_OUT_PP;   /* 4: GP output push-pull */
    led_cfg.GPIO_Output_Speed = 2;                 /* 2 MHz */

    MCAL_GPIO_Init(LED_PORT, &led_cfg);

    /* 3. Blink loop */
    while (1) {
        MCAL_GPIO_WritePin(LED_PORT, LED_PIN, 0);  /* LED ON (active low on many boards) */
        delay_ms(500);
        MCAL_GPIO_WritePin(LED_PORT, LED_PIN, 1);  /* LED OFF */
        delay_ms(500);
    }

    return 0;
}