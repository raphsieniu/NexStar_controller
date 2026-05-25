#ifndef GPIO_H
#define GPIO_H

#include "stm32f10x.h"

/*
//hardware defs for test purpose
#define PA0_ON GPIOA->ODR |= GPIO_ODR_ODR0
#define PA0_OFF GPIOA->ODR &= ~GPIO_ODR_ODR0
#define PA0_TOG GPIOA->ODR ^= GPIO_ODR_ODR0

#define PA1_ON GPIOA->ODR |= GPIO_ODR_ODR1
#define PA1_OFF GPIOA->ODR &= ~GPIO_ODR_ODR1
#define PA1_TOG GPIOA->ODR ^= GPIO_ODR_ODR1
*/


// AZIMUTH AXIS
#define AZ_SIG_PORT		GPIOA // port for signals from encoder
#define AZ_SPEED			0 // PA0
#define AZ_DIR				1 // PA1

#define AZ_MOT_PORT		GPIOB
#define AZ_MOT_EN			2
#define AZ_MOT_CW			0
#define AZ_MOT_CCW		1

#define AZ_MOT_EN_ON	AZ_MOT_PORT->ODR |= 1<<AZ_MOT_EN
#define AZ_MOT_EN_OFF	AZ_MOT_PORT->ODR &= ~(1<<AZ_MOT_EN)

#define AZ_DIR_CW			0
#define AZ_DIR_CCW		1


// ALTITUDE AXIS
#define ALT_SIG_PORT	GPIOA // port for signals from encoder
#define ALT_SPEED			2 // PA2
#define ALT_DIR				3 // PA3

#define ALT_MOT_PORT	GPIOA
#define ALT_MOT_EN		5
#define ALT_MOT_CW		6
#define ALT_MOT_CCW		7

#define ALT_MOT_EN_ON		ALT_MOT_PORT->ODR |= 1<<ALT_MOT_EN
#define ALT_MOT_EN_OFF	ALT_MOT_PORT->ODR &= ~(1<<ALT_MOT_EN)

#define ALT_DIR_CW		0
#define ALT_DIR_CCW		1


// SERIAL PORT
#define	UART_PORT	GPIOA
#define	UART_TX		9
#define	UART_RX		10
#define	UART_CTS	11
#define	UART_RTS	12

extern void GPIO_Init(void);
extern uint8_t AZ_GetDIR(void);
extern uint8_t ALT_GetDIR(void);

#endif
