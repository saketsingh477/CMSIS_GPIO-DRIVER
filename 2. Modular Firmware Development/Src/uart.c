/*
 * uart.c
 *
 *  Created on: 30-Mar-2026
 *      Author: Saket
 */

#include <stdint.h>
#include<stm32f4xx.h>

#define UARTCLKEN  (1U <<17)
#define TXEN (1U << 3) //TX control register enable
#define RXEN (1U << 2)  //RX control register enable

#define UART2EN (1U << 13)

#define SETXE (1U << 7) //data register enable
#define RXNE (1U << 5) //data register enable

#define GPIOAEN (1U << 0)
#define GPIOATX (2U << 4)
#define GPIOARX (2U << 6)

#define BAUDRATE 9600
#define PERIPHALCLK 16000000

void send_uart(int ch);
static uint16_t compute_buadrate(uint32_t periphalclk, uint32_t baudrate);

int __io_putchar(int ch) {
	send_uart(ch);
	ITM_SendChar(ch); // for SWV debugging purpose
	return ch;
}

void uart_init() {
// SET the GPIO clock and register
	RCC->AHB1ENR |= GPIOAEN; //GPIOA
	GPIOA->MODER &= ~(0xF << 4);
	GPIOA->MODER |= GPIOATX;
	GPIOA->MODER |= GPIOARX;

// For alternate function configuration
	GPIOA->AFR[0] &= ~(0xF << 8); //RESET bits 11 to 8
	GPIOA->AFR[0] |= (7U << 8); //SET bits 11 to 8
	GPIOA->AFR[0] |= (7U << 12);

	RCC->AHB1ENR |= (1U << 0);
	GPIOA->MODER &= ~(3U << 10);
	GPIOA->MODER |= (1U << 10);

	RCC->APB1ENR |= UARTCLKEN; //UART ENB

	USART2->BRR = compute_buadrate(PERIPHALCLK, BAUDRATE);
	USART2->CR1 = TXEN | RXEN | UART2EN;

	RCC->APB1ENR |= (1 << 0);



}

void send_uart(int ch) {
	while (!(USART2->SR & SETXE))
		;
	USART2->DR = (ch & 0xFF);
}

char recive_uart(void) {
	while (!(USART2->SR & RXNE))
		;
	return USART2->DR;
}

static uint16_t compute_buadrate(uint32_t periphalclk, uint32_t baudrate) {
	return ((periphalclk + (baudrate / 2)) / baudrate);
}

void led_on(void) {
	GPIOA->BSRR |= (1U << 5);
}
void led_off(void) {
	GPIOA->BSRR |= (1U << 21);
}

