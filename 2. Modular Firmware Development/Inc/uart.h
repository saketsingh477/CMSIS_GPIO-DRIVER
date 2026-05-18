/*
 * uart.h
 *
 *  Created on: 30-Mar-2026
 *      Author: Saket
 */

#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include<stm32f4xx.h>

void uart_init(void);
void send_uart(int ch);
char recive_uart(void);

void led_on(void);
void led_off(void);

#endif /* UART_H_ */
