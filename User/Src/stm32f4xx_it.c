/**
  ******************************************************************************
  * @file    Project/STM32F4xx_StdPeriph_Templates/stm32f4xx_it.c 
  * @author  MCD Application Team
  * @version V1.8.1
  * @date    27-January-2022
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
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
#include "stm32f4xx_it.h"
#include "main.h"

/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M4 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{

}



// //  KEY0 (PA0) 的中断处理
// void EXTI0_IRQHandler(void)
// {
//   if(EXTI_GetITStatus(EXTI_Line0) == SET)
//   {
//     delay_ms(10); // 简单消抖
//     if (KEY0 == 0) // 再次检查按键是否仍被按下
//     {
//       edit_mode = !edit_mode; // 切换编辑模式 (0=温度, 1=湿度)
//       update_oled_display = 1; // 设置更新标志
//     }
//   }
//   // 清除中断标记位
//   EXTI_ClearITPendingBit(EXTI_Line0);
// }
//
// //  KEY1 (PE2) 的中断处理
// void EXTI2_IRQHandler(void)
// {
//   if(EXTI_GetITStatus(EXTI_Line2) == SET)
//   {
//     delay_ms(10); // 简单消抖
//     if (KEY1 == 0) // 再次检查
//     {
//       if (edit_mode == 0) // 正在编辑温度
//       {
//         threshold_temp--;
//       }
//       else // 正在编辑湿度
//       {
//         threshold_humi--;
//       }
//       update_oled_display = 1; // 设置更新标志
//     }
//   }
//   // 清除中断标记位
//   EXTI_ClearITPendingBit(EXTI_Line2);
// }
//
// //  KEY2 (PE3) 的中断处理
// void EXTI3_IRQHandler(void)
// {
//   if(EXTI_GetITStatus(EXTI_Line3) == SET)
//   {
//     delay_ms(10); // 简单消抖
//     if (KEY2 == 0) // 再次检查
//     {
//       if (edit_mode == 0) // 正在编辑温度
//       {
//         threshold_temp++;
//       }
//       else // 正在编辑湿度
//       {
//         threshold_humi++;
//       }
//       update_oled_display = 1; // 设置更新标志
//     }
//   }
//   // 清除中断标记位
//   EXTI_ClearITPendingBit(EXTI_Line3);
// }
//
//
// void EXTI4_IRQHandler(void)
// {
//   if(EXTI_GetITStatus(EXTI_Line4) == SET)
//   {
//     delay_ms(10); // 简单消抖
//     if (KEY3 == 0)
//     {
//       // KEY3 (PE4) 被按下, 在这里添加功能 (如果需要)
//     }
//   }
//   // 清除中断标记位
//   EXTI_ClearITPendingBit(EXTI_Line4);
// }



/******************************************************************************/
/*                 STM32F4xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f4xx.s).                                               */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/**
  * @}
  */ 


