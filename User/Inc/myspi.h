#ifndef __MYSPI_H
#define __MYSPI_H

#include "stm32f4xx.h"
#include "delay.h"
#include "sys.h"

void MySPI_Config(void);
uint8_t sFLASH_SendByte(uint8_t byte);
uint16_t W25Q128_ReadDeviceID(void);
void W25Q128_WriteEnable(void);
void W25Q128_WriteDisable(void);
uint8_t   W25Q128_ReadStatus1(void);
void W25Q128_SectorErasure(uint32_t Addr);
void W25Q128_PageWrite(uint32_t Addr,uint8_t* buf,uint8_t len);
void W25Q128_ReadData(uint32_t Addr,uint8_t* buf,uint8_t len);

#endif
