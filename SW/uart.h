#ifndef UART_H
#define UART_H

#include "stm32f10x.h"

// main communication
extern uint8_t TxBuf1[256];
extern uint8_t RxBuf1[256];

extern uint8_t RxCnt;
extern uint8_t RxEnd;

extern uint8_t TxCnt;
extern uint8_t TxEnd;

extern uint8_t Parse;

void UART1_Init(void);
void UART1_SendByte(uint8_t data);
void UART1_SendData(uint8_t *data, uint8_t length);
void UART1_SendDataDMA(uint8_t *data, uint8_t length);

uint8_t UART1_ReadByte(void);

extern void USART1_IRQHandler(void);

// GPS module communication - for future use

/*
extern uint8_t TxBuf2[256];
extern uint8_t RxBuf2[256];

void UART2_Init(void);
void UART2_SendByte(uint8_t data);
void UART2_SendData(uint8_t *data, uint8_t length);

uint8_t UART2_ReadByte(void);
*/
#endif
