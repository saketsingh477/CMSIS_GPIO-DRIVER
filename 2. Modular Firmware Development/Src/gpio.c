/*
 * gpio.c
 *
 *  Created on: 16-Apr-2026
 *      Author: Saket
 */

#include <stdint.h>
#include<stm32f4xx.h>

void gpio_init(void){
 // Enable GPIOA clock
    RCC->AHB1ENR |= (1 << 0);

    // Set PA5 as output
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |=  (1 << (5 * 2));
}
//void led_on(void){
//	 GPIOA->ODR |= (1 << 5);   // LED ON
//}
//
//void led_off(void){
//	GPIOA->ODR &= ~(1 << 5);  // LED OFF
//}
