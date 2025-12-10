#ifndef __KEY_H
#define __KEY_H


#define KEY0 GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)
#define KEY1 GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_2)
#define KEY2 GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_3)
#define KEY3 GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_4)



#define KEY1_READ GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_3) /* 获取按键1的状态 */
#define KEY2_READ GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4) /* 获取按键2的状态 */




#include "stm32f4xx.h"

void Key_Config(void);
uint8_t Key_Scan(void);
void Key_EXTI_Config(void);
void Key_Loop_5ms(void);  /* 按键值获取，定时器调用，消抖 */
uint8_t Key_GetNum(void); /* 获取按键值 */

#endif
