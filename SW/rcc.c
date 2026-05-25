#include "rcc.h"

void RCC_Init(void)
{
	RCC->CR |= RCC_CR_HSEON;
	while(!(RCC->CR & RCC_CR_HSERDY));
	RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_SW_1; // PLL from HSE, system clock from PLL
	RCC->CFGR |= RCC_CFGR_PLLMULL9; // multiply fHSE by 9
	RCC->CR |=RCC_CR_PLLON;
	while (!(RCC->CR & RCC_CR_PLLRDY));
	RCC->CFGR |= RCC_CFGR_PPRE1_2; // fAPB1=fPLL/2
	RCC->CFGR &= ~(RCC_CFGR_PPRE1_0 & RCC_CFGR_PPRE1_1); // fAPB1=fPLL/2
}
