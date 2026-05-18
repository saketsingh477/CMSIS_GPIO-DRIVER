#include<stm32f4xx.h>
#include"gpio.h"
#include"uart.h"
#include"SysTick.h"


int main(void)
{
	gpio_init();
    while(1)
    {
        led_on();
        SysTick_Delayms(1000);             // wait
        led_off();
        SysTick_Delayms(1000);                   // wait
    }
}
