#include "clock.h"
#include "timer.h"
#include <stdint.h>
#include <string.h>
#include "registers.h"

/* SETUP:
PA2: MCU's transmitter
PA3: MCU's receiver
PB0: Button
PB1: LED
7;6uB2: Buzzer
*/

void UART_send (const char *str) {
        const int len = strlen(str);
        for (int i = 0; i < len; i++) {
                 while (!(*USART_SR & (1U << 7))) {}
                *USART_DR = str[i];
        }
}

void buzzer_on (void) {
        *GPIOB_ODR |= (1U << 2);
}

void buzzer_off (void) {
	*GPIOB_ODR &= ~(1U << 2);
}

void LED_toggle (void) {
        *GPIOB_ODR ^= (1U << 1);
}

void StartGame(void) {

	buzzer_on();
	UART_send("3\r\n");
	delay_ms(300);
	buzzer_off();
	delay_ms(600);

        buzzer_on();
	UART_send("2\r\n");
        delay_ms(300);
        buzzer_off();
        delay_ms(600);

        buzzer_on();
	UART_send("1\r\n");
        delay_ms(300);
        buzzer_off();
        delay_ms(600);

	buzzer_on();
        UART_send("Attention!\r\n");
        delay_ms(800);
        buzzer_off();
        delay_ms(20);

}

int main(void) {

	clock_init();
	timer_config();

	// config USART2 and GPIO

	// enable USART2 clock
	*RCC_APB1ENR |= (1U << 17);
	// enable GPIOA and GPIOB clocks
	*RCC_AHB1ENR |= 3U;

	// set A2 and A3 to Alternate Function mode
	*GPIOA_MODER &= ~(15U << 4);
	*GPIOA_MODER |= (10U << 4);

	// select USART2 as alternate function
	*GPIOA_AFRL &= ~(15U << 8);
	*GPIOA_AFRL |= (7U << 8);
        *GPIOA_AFRL &= ~(15U << 12);
        *GPIOA_AFRL |= (7U << 12);

	// set LED and Buzzer to Ouput mode
	*GPIOB_MODER &= ~(15U << 2);
	*GPIOB_MODER |= (5U << 2);

	// set Button to Input mode
	*GPIOB_MODER &= ~3U;
	// enable PULL DOWN resistor for Button
	*GPIOB_PUPDR &= ~3U;
	*GPIOB_PUPDR |= 2U;

	// enable USART transmitter and receiver
	*USART_CR1 |= (3U << 2);

	// select baud rate for USART (5000)
	*USART_BRR = 10000;

	// enable USART
	*USART_CR1 |= (1U << 13);

// -----------------------------------------------------
	// START MESSAGE
	const char start_msg[] = "Type S to start the game.\r\n";
	const char start_msg_s[] = "Did you mean \"s\"?\r\n";
	char r;

	UART_send(start_msg);

check_loop:
	while (!(*USART_SR & (1U << 5))) {}
	r = *USART_DR;
	if (r == 's' || r == 'S') {
		StartGame();
	}
	else {
		UART_send(start_msg_s);
		goto check_loop; 
	}
}
