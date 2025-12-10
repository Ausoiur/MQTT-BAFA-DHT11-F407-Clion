#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f4xx.h"
#include "sys.h"
#include "delay.h"

void Dht11_InputConfig(void);
void Dht11_OUTConfig(void);
int8_t DHT11_ReadByte(void);
int8_t DHT11_GetData(int8_t *humi,int8_t *temp,int8_t *humip,int8_t *tempip);

#endif
