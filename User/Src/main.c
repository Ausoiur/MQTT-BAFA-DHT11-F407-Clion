/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/main.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/** @addtogroup Template_Project
  * @{
  */ 

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

uint8_t *pSerial_Recive = NULL;      /* 从串口获取到数据的指针 */
uint8_t *pESP01S_Recive = NULL;      /* 从ESP01S获取到数据的指针 */
uint8_t LED_brightness;              /* LED亮度 */
uint8_t key_num = 0;                 /* 按键值 */
FlagStatus DHT11_Renew_Flag = RESET; /* DHT11更新数据标志位 */
uint8_t DHT11_data[4];               /* DHT11数据 */
char display_str[16];

int8_t humi=0;
int8_t temp=0;
int8_t humip=0;
int8_t tempip=0;
int8_t ret=0;
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Main program
  * @param  None
  * @retval None
  */


int main(void)
{
    delay_init(168); //延时初始化
    I2C_Configuration();
	OLED_Init();
    LED_Init();

    // RetargetInit(USART1);

    Key_Config();
    Serial_Init(&pSerial_Recive);
    ESP01S_Init(&pESP01S_Recive);
    Timer2_Init();

    LED_Set(LED2, LED_ON);
    OLED_CLS(); //清屏函数
    OLED_ShowStr(0, 1, "LED2:ON ",1);
    OLED_ShowStr(0, 2, "Key_Num:",1);
    OLED_ShowStr(0, 3, "humi:  .",1);
    OLED_ShowStr(0, 4, "temp:  .",1);

    while (1)
    {
        key_num = Key_GetNum(); /* 更新按键值 */
        if (key_num)
        {
            sprintf(display_str, "%d%% ", key_num);
            OLED_ShowStr(48, 2, display_str, 1);
            if (LED_State(LED2) == DISABLE)
            {
                MQTT_Set_LED(ENABLE, 100);
                OLED_ShowStr(0, 1, "LED2:ON#100",1);
                LED_Set(LED2, LED_ON);
            }
            else
            {
                MQTT_Set_LED(DISABLE, 0);
                LED_Set(LED2, LED_OFF);
                OLED_ShowStr(0, 1, "LED2:OFF   ",1);
            }
            key_num = 0;
        }

        ESP01S_ALL();                 /* ESP01S循环执行部分 */
        if (ESP01S_Rec_Flag() == SET) /* ESP01S接收到数据 */
        {
            Serial_Printf("ESP01S_Recive：%s\r\n", pESP01S_Recive);                  /* 串口打印接收数据 */
            if (strstr((const char *)pESP01S_Recive, ESP01S_MQTT_TOPIC_LED) != NULL) /* 巴法云的主题LED */
            {
                if (strstr((const char *)pESP01S_Recive, "msg=on") != NULL) /* 开灯信号 */
                {
                    OLED_ShowStr(0, 1, "LED2:ON    ",1);
                    LED_Set(LED2, LED_ON);

                    if (strstr((const char *)pESP01S_Recive, "msg=on#") != NULL) /* 开灯亮度信号 */
                    {
                        LED_brightness = atoi(strstr((const char *)pESP01S_Recive, "msg=on#") + strlen("msg=on#")); /* 获取开灯亮度信号 */
                        sprintf(display_str, "%d%% ", LED_brightness);
                        OLED_ShowStr(0, 0, display_str, 1);
                    }
                }
                else if (strstr((const char *)pESP01S_Recive, "msg=off") != NULL) /* 关灯信号 */
                {
                    LED_Set(LED2, LED_OFF);
                    OLED_ShowStr(0, 1, "LED2:OFF   ",1);
                }
            }
        }

        if (Serial_Rec_Flag() == SET) /* 串口接收到数据 */
        {
            Serial_Printf("Serial_Recive：%s\r\n", pSerial_Recive); /* 串口打印接收数据 */
            ESP01S_Send_String(pSerial_Recive);
        }

        if (DHT11_Renew_Flag == SET)
        {
            ret = DHT11_GetData(&humi,&temp,&humip,&tempip);
            DHT11_data[0]=humi;
            DHT11_data[1]=humip;
            DHT11_data[2]=temp;
            DHT11_data[3]=tempip;
            if (!ret)
            {
                sprintf(display_str, "%d%% ", DHT11_data[0]);
                OLED_ShowStr(28, 3, display_str, 1);
                sprintf(display_str, "%d%% ", DHT11_data[1]);
                OLED_ShowStr(44, 3, display_str, 1);
                sprintf(display_str, "%d%% ", DHT11_data[2]);
                OLED_ShowStr(28, 4, display_str, 1);
                sprintf(display_str, "%d%% ", DHT11_data[3]);
                OLED_ShowStr(44, 4, display_str, 1);
            }
            MQTT_Send_humi_temp(DHT11_data[0], DHT11_data[1], DHT11_data[2], DHT11_data[3]);
            DHT11_Renew_Flag = RESET;
        }
    }








}



//==========================================================
//	函数名称：	TIM2_IRQHandler_Loop
//	函数功能：	定时器2中断回调函数，中断间隔1ms
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void TIM2_IRQHandler_Loop(void)
{
    static uint16_t MQTT_cnt = 0; /* 计数 */
    MQTT_cnt++;
    MQTT_cnt %= 60000;

    if (MQTT_cnt % 5 == 0) /* 5ms执行一次 */
        Key_Loop_5ms();    /* 按键检测 */

    if (MQTT_cnt % 1000 == 1) /* 1s执行一次 */
        ESP01S_Loop_1s();     /* ESP01S定时执行部分 */

    if (MQTT_cnt % 2000 == 2)   /* 2s执行一次 */
        DHT11_Renew_Flag = SET; /* 更新DHT11数值 */
}
