#ifndef _ESP01S_H
#define _ESP01S_H

#include <stdlib.h>
#include "Usart.h"
#include "Serial.h"
#include "delay.h"

#define ESP01S_USART USART3                                           /* ESP01S连接的串口 */
#define ESP01S_BUF_SIZE USART_BUF_SIZE                                /* ESP01S一次收发数据长度 */
#define ESP01S_USART_INIT(x) Uart3_Config(x)                           /* ESP01S连接串口初始化 */
#define ESP01S_Printf(...) UsartPrintf(ESP01S_USART, __VA_ARGS__)     /* ESP01S发送数据 */
#define ESP01S_MQTT_INFO "AT+CIPSTART=\"TCP\",\"bemfa.com\",8344\r\n" /* 连接巴法云的AT指令 */
#define MQTT_PING_CMD "cmd=0&msg=ping\r\n"                            /* 心跳命令 */
#define MQTT_PING_REC "cmd=0&res=1"                                   /* 心跳返回信息 */
#define MQTT_PING_TIME_MAX 30                                         /* MQTT心跳最长时间(秒) */

extern char ESP01S_MQTT_TOPIC_LED[]; /* 连接巴法云的主题LED */

typedef enum
{
    MQTT_Cmd_Add = 1,       /* 添加订阅 */
    MQTT_Cmd_Send = 2,      /* 发布 */
    MQTT_Cmd_AddAndRec = 3, /* 订阅并获取一次历史信息 */
    MQTT_Cmd_RecTime = 7,   /* 获取时间 */
    MQTT_Cmd_RecSend = 9,   /* 获取一次已发消息 */
} _MQTT_Cmd;                /* MQTT命令 */

void ESP01S_Init(uint8_t **buf);                                                          /* 初始化ESP01S */
FlagStatus ESP01S_Rec_Flag(void);                                                         /* ESP01S接收到数据标志位 */
void ESP01S_ALL(void);                                                                    /* ESP01S循环执行部分 */
void ESP01S_Loop_1s(void);                                                                /* ESP01S定时执行部分 */
void MQTT_Set_LED(FunctionalState state, uint8_t num);                                    /* LED控制 */
void MQTT_Send_humi_temp(uint8_t humi, uint8_t humi_dec, uint8_t temp, uint8_t temp_dec); /* 发送温湿度 */
void ESP01S_On_Line_Feedback(void);                                                       /* ESP01S在线反馈 */
void ESP01S_Send_String(uint8_t *string);                                                 /* 发送数据到ESP01S */

#endif

