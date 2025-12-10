#ifndef __LED_H
#define __LED_H


#include "stm32f4xx.h"

// void LED_Config(void);

#define LEDNums 2 // LED总数量

typedef enum
{
    LED1,
    LED2
} LEDNumber; // LED代号

typedef enum
{
    LED_OFF,
    LED_ON,
    LED_Change
} LEDState; // LED状态设置

// LED对应GPIO
typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
} LEDPort;

// LED初始化
void LED_Init(void);

FunctionalState LED_State(LEDNumber LED_num);    /* 获取LED状态 */
void LED_Set(LEDNumber LED_num, LEDState State); /* LED状态设置 */


#endif
