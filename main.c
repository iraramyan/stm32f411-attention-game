#include "clock.h"
#include "timer.h"
#include "uart.h"
#include "gpio.h"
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
		UART_send("Too early!\r\n");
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
	uint32_t res_ms = (end - start) / 10U - 20U;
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
	GPIO_init();
	UART_init();

	char r;

	UART_send("Type S to start the game.\r\n");

	while (1) {
        	while (!(*USART_SR & (1U << 5))) {}
        	r = *USART_DR;
		if (r == '\n' || r == '\r') {} // ignore
        	else if (r == 's' || r == 'S') {
                	StartGame();
        	}
        	else {
                	UART_send("Did you mean \"s\"?\r\n");
        	}
	}
}
