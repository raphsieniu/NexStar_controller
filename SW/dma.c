#include "dma.h"
#include "uart.h"

void DMA1_Init(void)
{
	RCC->AHBENR |= RCC_AHBENR_DMA1EN;
	
	DMA1_Channel4->CPAR = (uint32_t)&USART1->DR;
	DMA1_Channel4->CCR |= DMA_CCR4_PL_1 |DMA_CCR4_MINC | DMA_CCR4_DIR;
}

void DMA1_IRQHandler(void)
{
	if(DMA1->ISR & DMA_ISR_TCIF4)
	{
		TxEnd=1;
		DMA1->IFCR |= DMA_IFCR_CTCIF4;
	}
}
