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
PB2: Buzzer
*/

void num2str(uint32_t num, char *res) {
    int i = 0;
    if (num == 0) {
        res[i++] = '0';
    } else {
        while (num > 0) {
            res[i++] = num % 10 + '0';
            num /= 10;
        }
    }
    res[i] = '\0';

    for (int j = 0, k = i - 1; j < k; j++, k--) {
        char t = res[j]; res[j] = res[k]; res[k] = t;
    }
}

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

void LED_on (void) {
        *GPIOB_ODR |= (1U << 1);
}

void LED_off (void) {
	*GPIOB_ODR &= ~(1U << 1);
}

uint32_t randomWait(void) {
	volatile uint32_t seed = *TIM2_CNT;
	seed = seed * 1664525U + 1013904223U;
	// put in range [1000-5000]ms
	seed = seed % 4001;
	seed += 1000;
	return seed;
}

void StartGame(void) {

	buzzer_on();
	LED_on();
	UART_send("3\r\n");
	delay_ms(300);
	buzzer_off();
	LED_off();
	delay_ms(600);

        buzzer_on();
	LED_on();
	UART_send("2\r\n");
        delay_ms(300);
        buzzer_off();
	LED_off();
        delay_ms(600);

        buzzer_on();
	LED_on();
	UART_send("1\r\n");
        delay_ms(300);
        buzzer_off();
	LED_off();
        delay_ms(600);

	buzzer_on();
        UART_send("Attention!\r\n");
        delay_ms(800);
        buzzer_off();
        delay_ms(20);

	// generate a random wait (in ms)
	uint32_t wait = randomWait();
	// wait that much
	delay_ms(wait);
	// turn on the led
	LED_on();
	// record time NOW (in ticks)
	uint32_t start = *TIM2_CNT;
	uint32_t end;

read_button:
	if (*GPIOB_IDR & 1U) {
		delay_ms(20);
	}
	if (*GPIOB_IDR & 1U) {
		// record time WHEN PRESSED
		end = *TIM2_CNT;
		LED_off();
	}
	else {
		goto read_button;
	}

	// get the result by subtracing ticks
	// but one ms = 10 ticks => calculate ms
	uint32_t res_ms = (end - start) / 10U + 20U;
	UART_send("You caught the LED in ");

	// convert result to string
	char res[11];
	num2str(res_ms, res);
	// send the result
	UART_send(res);

	UART_send(" ms!!\r\n");
	UART_send("Press RESET to continue\r\n");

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
	char r;

	UART_send("Type S to start the game.\r\n");

check_loop:
        while (!(*USART_SR & (1U << 5))) {}
        r = *USART_DR;
        if (r == 's' || r == 'S') {
                StartGame();
        }
        else {
                UART_send("Did you mean \"s\"?\r\n");
                goto check_loop;
        }
}
