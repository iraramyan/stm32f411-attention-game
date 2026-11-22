#include "gpio.h"
#include "registers.h"

void GPIO_init(void) {

	// enable GPIOA/GPIOB clocks
	*RCC_AHB1ENR |= 3U;

	// set PB0 to input mode
	*GPIOB_MODER &= ~3U;

	// set PB2 and PB1 to output mode
	*GPIOB_MODER &= ~(3U << 2);
	*GPIOB_MODER &= ~(3U << 4);
	*GPIOB_MODER |= (5U << 2);

	// set PA2 and PA3 to Alternate Function mode
	*GPIOA_MODER &= ~(3U << 4);
	*GPIOA_MODER &= ~(3U << 6);
	*GPIOA_MODER |= (10U << 4);

	// select USART2 as AF
	*GPIOA_AFRL &= ~(15U << 8);
	*GPIOA_AFRL &= ~(15U << 12);
	*GPIOA_AFRL |= (7U << 8);
	*GPIOA_AFRL |= (7U << 12);

	// set Pull Down register for PB0
	*GPIOB_PUPDR &= ~3U;
	*GPIOB_PUPDR |= 2U;

}

void buzzer_on (void) {
        *GPIOB_ODR |= (1U << 2);
}

void buzzer_off (void) {
        *GPIOB_ODR &= ~(1U << 2);
}

void LED_on (void) {
        *GPIOB_ODR |= (1U << 1);
}

void LED_off (void) {
        *GPIOB_ODR &= ~(1U << 1);
}
