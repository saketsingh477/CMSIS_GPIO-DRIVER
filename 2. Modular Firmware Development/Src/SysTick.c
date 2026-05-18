/*
 * SysTick.c
 *
 *  Created on: 16-Apr-2026
 *      Author: Saket
 */

#include<stm32f4xx.h>

#define SYSTLOAD 16000
#define SYSTENB (1U <<0)
#define SYST_CLKSRC (1U <<2)
#define SYST_CLKFLAG (1U <<16)

void SysTick_Delayms(int delay){
	SysTick->LOAD = SYSTLOAD;

	SysTick->VAL = 0;
	SysTick->CTRL = SYSTENB | SYST_CLKSRC;

	for(int i=0; i<delay;i++){
		while((SysTick->CTRL & SYST_CLKFLAG)==0){

		}
	}

	SysTick->VAL = 0;
}

