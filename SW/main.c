#include "stm32f10x.h"
#include "system.h"
#include "rcc.h"
#include "gpio.h"
#include "tim.h"
#include "uart.h"
#include "dma.h"

#include <stdio.h>

int main(void)
{
	RCC_Init();
	SysTick_Init();
	GPIO_Init();
	UART1_Init();
	DMA1_Init();
	TIM_PWM_Init();
	//TIM_SPD_Init();
	
	TIM_PWM_Start();
	
	sprintf(TxBuf1, "Bello!");
	
	while(1)
	{
		/*
		TIM_PWM_AZ(1000,DIR_CW);
		TIM_PWM_ALT(1000,DIR_CW);
		delay_ms(5000);
		TIM_PWM_AZ(1000,DIR_CCW);
		TIM_PWM_ALT(1000,DIR_CCW);
		delay_ms(5000);
		*/
		UART1_SendData(TxBuf1,6);
		delay_ms(1000);
	}
}
