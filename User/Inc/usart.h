#ifndef __UART_H
#define __UART_H

#include "stm32f4xx.h"
#include "string.h"
#include "stdio.h"
#include <stdarg.h>
#include "delay.h"

#define SEND_LEN 1024
#define RECV_LEN 1024
#define USART_BUF_SIZE 100 /* USART一次收发数据长度 */

extern uint8_t Recvbuf[RECV_LEN];
extern uint8_t Sendbuf[SEND_LEN]; //存储发送的数据

extern uint8_t Rcvbuf[12]; //存储最终消息
extern uint8_t Tmpbuf[12]; //临时存储
extern uint8_t rcvflag;
extern uint8_t Recvflag;


void MyUart1DMA_SendConfig(void);
void MyUart1DMA_RecvConfig(void);
void Uart1_Config(uint32_t BaudRate);
void Uart3_Config(uint32_t BaudRate);
void Send_String(USART_TypeDef* USARTx,char *str);
void MYDMA_Enable(DMA_Stream_TypeDef *DMA_Streamx,u16 ndtr);
void UsartPrintf(USART_TypeDef *USARTx, char *fmt, ...);                  /* 串口格式化打印 */
void USART1_IRQHandler_Callback(uint8_t data, FlagStatus idle);           /* 串口1中断回调函数 */
void USART3_IRQHandler_Callback(uint8_t data, FlagStatus idle);           /* 串口2中断回调函数 */



#endif