#ifndef SYSTEM_H
#define SYSTEM_H

#include "stm32f10x.h"

extern void SysTick_Init(void);
extern void SysTick_Handler(void);
void delay_ms(uint16_t delay);

#endif
