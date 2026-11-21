#include "clock.h"
#include "registers.h"

void clock_init(void) {

	// GOAL: 100MHz clock

	// turn on HSE oscillator (25MHz)
	*RCC_CR |= (1U << 16);
	// wait until HSE is ready
	while (!(*RCC_CR & (1U << 17))) {}
	// switch to it
	*RCC_CFGR &= ~3U;
	*RCC_CFGR |= 1U;
	// make sure it's the system clock
	while (!(*RCC_CFGR & (1U << 2))) {}

	// accelerate the clock using PLL
	// M = 25
	*RCC_PLLCFGR &= ~63;
	*RCC_PLLCFGR |= 25U;
	// N = 200
	*RCC_PLLCFGR &= ~(511U << 6);
	*RCC_PLLCFGR |= (200U << 6);
	// P = 2
	*RCC_PLLCFGR &= ~(3U << 16);
	// set HSE as PLL's input clock
	*RCC_PLLCFGR |= (1U << 22);

	// set CPU wait state
	*FLASH_ACR &= ~(15U);
	*FLASH_ACR |= 3U;
	// enable PRFTEN
	*FLASH_ACR |= (1U << 8);
	// enable ICEN
	*FLASH_ACR |= (1U << 9);
	// enable DCEN
	*FLASH_ACR |= (1U << 10);

	// configure APB1 prescaler
	*RCC_CFGR &= ~(7U << 10);
	*RCC_CFGR |= (4U << 10);

	// turn on PLL clock
	*RCC_CR |= (1U << 24);
	// wait until its ready
	while (!(*RCC_CR & (1U << 25))) {}
	// switch to PLL
	*RCC_CFGR &= ~3U;
	*RCC_CFGR |= 2U;
	// make sure system clock is PLL
	while (!(*RCC_CFGR & (2U << 2))) {}

	// done!!

}
