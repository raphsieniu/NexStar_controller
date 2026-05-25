#include "tim.h"
#include "gpio.h"

void TIM_PWM_Init(void) // TIM3
{
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	TIM_PWM->PSC=719;
	TIM_PWM->ARR=999;
	TIM_PWM->CR1 |= TIM_CR1_ARPE;

	//ALT_PWM_CW - CH1(PA6)
	TIM_PWM->CCMR1 |= TIM_CCMR1_OC1PE | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2;

	//ALT_PWM_CCW - CH2(PA7)
	TIM_PWM->CCMR1 |= TIM_CCMR1_OC2PE | TIM_CCMR1_OC2M_1 | TIM_CCMR1_OC2M_2;

	//AZ_PWM_CW - CH3(PB0)
	TIM_PWM->CCMR2 |= TIM_CCMR2_OC3PE | TIM_CCMR2_OC3M_1 | TIM_CCMR2_OC3M_2;

	//AZ_PWM_CCW - CH4(PB1)
	TIM_PWM->CCMR2 |= TIM_CCMR2_OC4PE | TIM_CCMR2_OC4M_1 | TIM_CCMR2_OC4M_2;
	
	TIM_PWM->CCER |= TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC4E;
	
	AZ_MOT_EN_ON;
	ALT_MOT_EN_ON;
}

void TIM_PWM_Start(void)
{
	TIM_PWM->CR1 |= TIM_CR1_CEN;
}

void TIM_PWM_Stop(void)
{
	TIM_PWM->CR1 &= ~TIM_CR1_CEN;
}

void TIM_PWM_AZ(uint16_t speed, uint8_t dir)
{
	if(speed==0) AZ_MOT_EN_OFF;
	else AZ_MOT_EN_ON;
	
	if(speed>999) speed=999;
	
	if(dir==DIR_CW)
	{
		TIM_PWM->CCR4 = 0;
		TIM_PWM->CCR3 = speed;
	}
	else if(dir==DIR_CCW)
	{
		TIM_PWM->CCR3 = 0;
		TIM_PWM->CCR4 = speed;
	}
	else
	{
		TIM_PWM->CCR3 = 0;
		TIM_PWM->CCR4 = 0;
	}
		
}

void TIM_PWM_ALT(uint16_t speed,uint8_t dir)
{
	if(speed==0) ALT_MOT_EN_OFF;
	else ALT_MOT_EN_ON;
	
	if(speed>999) speed=999;
	
	if(dir==DIR_CW)
	{
		TIM_PWM->CCR2 = 0;
		TIM_PWM->CCR1 = speed;
	}
	else if(dir==DIR_CCW)
	{
		TIM_PWM->CCR2 = speed;
		TIM_PWM->CCR1 = 0;
	}
	else
	{
		TIM_PWM->CCR1 = 0;
		TIM_PWM->CCR2 = 0;
	}
}

void TIM_SPD_Init(void) // TIM3
{
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	
	//TIM_SPD->PSC = 
	TIM_SPD->CR1 |= TIM_CR1_ARPE;

	//AZ_SPD - CH1(PA0)
	TIM_SPD->CCMR1 |= TIM_CCMR1_CC1S_0 | TIM_CCMR1_IC1F_0; // input capture

	//ALT_SPD - CH3(PA2)
	TIM_SPD->CCMR2 |= TIM_CCMR2_CC3S_0 | TIM_CCMR2_IC3F_0; // input capture
	
	TIM_SPD->CCER |= TIM_CCER_CC1E | TIM_CCER_CC3E;
	
	TIM_SPD->CNT = 0;
}

void TIM_SPD_Start(void)
{
	TIM_SPD->CR1 |= TIM_CR1_CEN;
}

void TIM_SPD_Stop(void)
{
	TIM_SPD->CR1 &= ~TIM_CR1_CEN;
}
