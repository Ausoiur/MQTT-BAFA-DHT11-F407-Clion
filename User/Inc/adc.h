#ifndef __ADC_H
#define __ADC_H

#include "stm32f4xx.h"



void STM32_ADCConfig(void);
uint16_t STM32_ADCGetValue(void);
void LDR_Config(void);
void MyLDR_GetValue(void);


#endif
