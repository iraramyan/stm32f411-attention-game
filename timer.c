#include "timer.h"
#include <stdint.h>
#include "registers.h"

// GOAL: configure TIM2 timer, write ms_delay function,

void timer_config(void) {

	// enable RCC clock
	*RCC_APB1ENR |= 1U;

	// make it tick 10 times per millisecond
	*TIM2_PSC = 9999;
	*TIM2_ARR = 0xFFFFFFFF; // free-running 32-bit counter
	// force an update right now (so PSC and ARR are in use)
	*TIM2_EGR |= 1U;
	// clear status register
	*TIM2_SR &= ~1U;
	// enable TIM2
	*TIM2_CR1 |= 1U;

	// done!!
}


// blocking delay function, chosen deliberately
void delay_ms(uint32_t ms) {
	// start ticks are recorded
	uint32_t start = *TIM2_CNT;
	// desired milliseconds are converted to ticks
	uint32_t ticks = ms * 10;
	// time is measured with ticks
	while ((uint32_t)(*TIM2_CNT - start) < ticks) {}
}
