#ifndef TIM_H
#define TIM_H

#include "stm32f10x.h"

#define TIM_PWM	TIM3
#define TIM_SPD	TIM2
#define DIR_CW	0
#define DIR_CCW	1

void TIM_PWM_Init(void);
void TIM_PWM_Start(void);
void TIM_PWM_Stop(void);
void TIM_PWM_AZ(uint16_t speed, uint8_t dir);
void TIM_PWM_ALT(uint16_t speed, uint8_t dir);

void TIM_SPD_Init(void);
void TIM_SPD_Start(void);
void TIM_SPD_Stop(void);

#endif
