#include "system.h"

static volatile uint16_t DELAY_MS=0;

void SysTick_Init(void)
{
	SysTick->CTRL |= SysTick_CTRL_ENABLE | SysTick_CTRL_TICKINT;
	SysTick->LOAD = 8999;
	//SysTick->LOAD = 71999;
}

void SysTick_Handler(void)
{
	if(DELAY_MS>0) DELAY_MS--;
}

void delay_ms(uint16_t delay)
{
	DELAY_MS=delay;
	while(DELAY_MS>0);
}
