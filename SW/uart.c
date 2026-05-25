#include "uart.h"

uint8_t TxBuf1[256]={0};
uint8_t RxBuf1[256]={0};

uint8_t RxCnt=0;
uint8_t RxEnd=0;

uint8_t TxCnt=0;
uint8_t TxEnd=0;

uint8_t Parse=0;

void UART1_Init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	USART1->BRR = 0;
	USART1->BRR = 0x1D4C;
	USART1->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE | USART_CR1_UE;
}

void UART1_SendByte(uint8_t data)
{
	USART1->DR=data;
	while(!(USART1->SR & USART_SR_TXE));
}

void UART1_SendData(uint8_t *data, uint8_t length)
{
	for(uint8_t i=0; i<length; i++)
	{
		UART1_SendByte(*(data+i));
	}
}

void UART1_SendDataDMA(uint8_t *data, uint8_t length)
{
	while(TxEnd==0);
	DMA1_Channel4->CMAR = (uint32_t)&data;
	DMA1_Channel4->CNDTR = length;
	DMA1_Channel4->CCR |= DMA_CCR4_EN;
	USART1->DR = *data;
	TxEnd=0;
}

uint8_t UART1_ReadByte(void)
{
	return (uint8_t)USART1->DR;
}

void USART1_IRQHandler()
{
	uint16_t status = USART1->SR;
	uint8_t temp;
	
	if(status & USART_SR_RXNE)
	{
		if(RxEnd==1)
		{
			RxEnd=0;
			RxCnt=0;
		}
		RxBuf1[RxCnt++] = (uint8_t)USART1->DR;
		if(RxCnt==0xFF) RxCnt=0xFF;
	}
	
	if(status & USART_SR_IDLE)
	{
		RxEnd=1;
		Parse=1;
		status = USART1->SR;
		temp = (uint8_t)USART1->DR;
	}
	
	NVIC_ClearPendingIRQ(USART1_IRQn);
}

/*
void UART2_Init(void)
{
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
}

void UART2_SendByte(uint8_t data)
{
	while(!(USART2->SR & USART_SR_TXE));
	USART2->DR=data;
	while(!(USART2->SR & USART_SR_TC));
}

void UART2_SendData(uint8_t *data, uint8_t length)
{
	for(uint8_t i=0; i<length; i++)
	{
		UART2_SendByte(*(data+i));
	}
}

uint8_t UART2_ReadByte(void)
{
	return (uint8_t)USART2->DR;
}
*/
