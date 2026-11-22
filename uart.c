#include "uart.h"
#include "registers.h"
#include <string.h>

void UART_send (const char *str) {
        const int len = strlen(str);
        for (int i = 0; i < len; i++) {
                 while (!(*USART_SR & (1U << 7))) {}
                *USART_DR = str[i];
        }
}

void UART_init (void) {

	// enable USART2 clock
	*RCC_APB1ENR |= (1U << 17);

	// enable transmitter and receiver
	*USART_CR1 |= (1U << 2);
	*USART_CR1 |= (1U << 3);

	// set baud rate (115200)
	*USART_BRR = 434;

	// enable USART
	*USART_CR1 |= (1U << 13);

}
