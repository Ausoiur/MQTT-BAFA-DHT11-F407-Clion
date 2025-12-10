#ifndef __TIM_H
#define __TIM_H

#include "stm32f4xx.h"
#include "main.h"

void Tim6_Config(void);

void Tim7_Config(void);

void LED0_PWMConfig(void);

void LED1_PWMConfig(void);

void Timer2_Init(void);          /* 定时器2初始化 */
void TIM2_IRQHandler_Loop(void); /* 定时器2中断回调函数，中断间隔1ms */

#endif
