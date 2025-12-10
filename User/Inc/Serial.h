#ifndef __SERIAL_H
#define __SERIAL_H

#include "Usart.h"

#define SERIAL_USART USART1                                       /* 打印串口连接的串口 */
#define SERIAL_BUF_SIZE USART_BUF_SIZE                            /* 打印串口一次收发数据长度 */
#define SERIAL_USART_INIT(x) Uart1_Config(x)                       /* 打印串口连接串口初始化 */
#define Serial_Printf(...) UsartPrintf(SERIAL_USART, __VA_ARGS__) /* 打印串口发送数据 */

void Serial_Init(uint8_t **buf);  /* 打印串口初始化 */
FlagStatus Serial_Rec_Flag(void); /* 串口接收到数据标志位 */

#endif

