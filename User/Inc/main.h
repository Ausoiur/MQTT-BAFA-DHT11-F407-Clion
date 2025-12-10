/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/main.h 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Header for main.c module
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
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

/* Includes ------------------------------------------------------------------*/

#include "stm32f4xx.h"
#include "delay.h"
#include "key.h"
#include "led.h"
#include "beep.h"
#include "tim.h"
#include "usart.h"
#include "IO_Retarget.h"
#include "dht11.h"
// #include "hcsr04.h"
// #include "wdg.h"
// #include "rtc.h"
// #include "adc.h"
// #include "myiic.h"
#include "iicoled.h"
#include "myspi.h"
#include "ESP01S.h"
#include "Serial.h"




/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
extern volatile int8_t g_humi;
extern volatile int8_t g_temp;
extern int8_t threshold_humi;
extern int8_t threshold_temp;
extern volatile uint8_t edit_mode; // 0=编辑温度, 1=编辑湿度
// 2. 添加一个标志位，用于在中断和主循环之间通信
extern volatile uint8_t update_oled_display;
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
void TimingDelay_Decrement(void);

#endif /* __MAIN_H */

