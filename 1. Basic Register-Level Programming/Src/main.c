#include "stm32f4xx.h"

void delay(void)
{
    for(volatile int i = 0; i < 2000000; i++);  // simple delay
}

int main(void)
{
    // Enable GPIOA clock
    RCC->AHB1ENR |= (1 << 0);

    // Set PA5 as output
    GPIOA->MODER &= ~(3 << (5 * 2));  // clear
    GPIOA->MODER |=  (1 << (5 * 2));  // output

    while(1)
    {
        GPIOA->ODR |= (1 << 5);   // LED ON
        delay();

        GPIOA->ODR &= ~(1 << 5);  // LED OFF
        delay();
    }
}
