#ifndef __MYIIC_H
#define __MYIIC_H

#include "stm32f4xx.h"
#include "delay.h"
#include "sys.h"

void MyIIC_Config(void);
void MyIIC_SDA(GPIOMode_TypeDef SDA_Mode);
void MyIIC_Start(void);
void MyIIC_Stop(void);
void MyIIC_SendByte(uint8_t data);
uint8_t MyIIC_RecvByte(void);
uint8_t MyIIC_WaitAck(void);
void MyIIC_SendAck(uint8_t ack);

#endif

