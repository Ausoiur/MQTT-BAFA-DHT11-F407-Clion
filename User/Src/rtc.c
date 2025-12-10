#include "rtc.h"
#include "sys.h"

#define  RTC_LSE

void Rtc_Config(void)
{
	RTC_InitTypeDef RTC_InitStruct;
	RTC_DateTypeDef  RTC_DateStruct;
	RTC_TimeTypeDef  RTC_TimeStruct;
	//1.使能时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
	
	//2.打开写使能
	PWR_BackupAccessCmd(ENABLE);

	//使能LSE时钟
	RCC_LSEConfig(RCC_LSE_ON);
	
	//等待LSE时钟准备
	while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)
	{
	}
	//选择LSE时钟源
	RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);

	//RTC时钟使能
	RCC_RTCCLKCmd(ENABLE);
	
	//关闭RTC的写保护，等待就绪
	RTC_WaitForSynchro();
	
	RTC_InitStruct.RTC_HourFormat=RTC_HourFormat_24; //24小时制
	RTC_InitStruct.RTC_AsynchPrediv=0xFF; //同步分频 
	RTC_InitStruct.RTC_SynchPrediv=0x7F; //异步分频
	//Rtc初始化
	RTC_Init(&RTC_InitStruct);
	
	//设置日期
	RTC_DateStruct.RTC_Year=25;
	RTC_DateStruct.RTC_Month=RTC_Month_November; //月份
	RTC_DateStruct.RTC_Date=5; //日
	RTC_DateStruct.RTC_WeekDay=RTC_Weekday_Wednesday; //星期
	RTC_SetDate(RTC_Format_BIN, &RTC_DateStruct);
	
	//设置时间
	RTC_TimeStruct.RTC_Hours=15;
	RTC_TimeStruct.RTC_Minutes=50;
	RTC_TimeStruct.RTC_Seconds=10;
	RTC_TimeStruct.RTC_H12=RTC_H12_PM;
	RTC_SetTime(RTC_Format_BIN, &RTC_TimeStruct);

}




void rtc_init(void)
{
    RTC_InitTypeDef RTC_InitStruct;
    RTC_DateTypeDef RTC_DateStruct;
    RTC_TimeTypeDef RTC_TimeStruct;
     
	  //备份的标志位  跟做的记号不一样
    if(RTC_ReadBackupRegister(RTC_BKP_DR0)!=0x8888)
		{
        //1.开启PWR时钟
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
        
        //2.使能PWR中RTC寄存器的写操作
        PWR_BackupAccessCmd(ENABLE);
#if defined RTC_LSE        
        //3.使能LSE，选择LSE作为RTC时钟源
        RCC_LSEConfig(RCC_LSE_ON);
        //等待LSE就绪
        while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)!=SET);
        //选择LSE作为RTC时钟源
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
#elif defined  RTC_LSI
			/* Enable the LSI OSC */ 
			RCC_LSICmd(ENABLE);
			
			/* Wait till LSI is ready */  
			while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET)
			{
			}
			
			/* Select the RTC Clock Source */
			RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
#endif		
			
        //4.使能RTC时钟
        RCC_RTCCLKCmd(ENABLE);
        
        //5.关闭RTC的写保护，等待就绪
        RTC_WaitForSynchro();

        //6.配置RTC的分频系数和时间格式  1Hz
        RTC_InitStruct.RTC_HourFormat = RTC_HourFormat_24;//24小时格式
        RTC_InitStruct.RTC_AsynchPrediv = 0x7f;//异步预分频系数,尽量大 128分频
        RTC_InitStruct.RTC_SynchPrediv = 0xff;//同步预分频系数 256分频
        RTC_Init(&RTC_InitStruct);
        
        //7.设置初始日期和时间
        RTC_DateStruct.RTC_Year = 0x22;//年
        RTC_DateStruct.RTC_Month = RTC_Month_June;//月
        RTC_DateStruct.RTC_Date = 0x26;//日
        RTC_DateStruct.RTC_WeekDay = RTC_Weekday_Sunday;//星期日
        RTC_SetDate(RTC_Format_BCD,&RTC_DateStruct);
        
        RTC_TimeStruct.RTC_H12 = RTC_H12_PM;
        RTC_TimeStruct.RTC_Hours = 0x14;//时
        RTC_TimeStruct.RTC_Minutes = 0x42;//分
        RTC_TimeStruct.RTC_Seconds = 0x50;//秒
        RTC_SetTime(RTC_Format_BCD,&RTC_TimeStruct);
        
        //8.写备份寄存器
        RTC_WriteBackupRegister(RTC_BKP_DR0,0x8888); //标志号
    }
		else //跟做的记号一样  则不需要设置时间
		{
        //1.开启PWR时钟
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
        
        //2.使能PWR中RTC寄存器的写操作
        PWR_BackupAccessCmd(ENABLE);
#if defined RTC_LSE        
        //3.使能LSE，选择LSE作为RTC时钟源
        RCC_LSEConfig(RCC_LSE_ON);
        //等待LSE就绪
        while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)!=SET);
        //选择LSE作为RTC时钟源
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
#elif defined  RTC_LSI
				/* Enable the LSI OSC */ 
				RCC_LSICmd(ENABLE);

				/* Wait till LSI is ready */  
				while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET)
				{
				}

				/* Select the RTC Clock Source */
				RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
#endif		
			
        //4.使能RTC时钟
        RCC_RTCCLKCmd(ENABLE);
        
        //5.关闭RTC的写保护，等待就绪
        RTC_WaitForSynchro();
		}
		
		
		
}

//void rtc_set_time(u8 hour,u8 min,u8 sec)
//{
//    RTC_TimeTypeDef RTC_TimeStruct;
//    
//    //1.开启PWR时钟
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
//        
//    //2.使能PWR中RTC寄存器的写操作
//    PWR_BackupAccessCmd(ENABLE);
//    
//    //3.关闭RTC的写保护，等待就绪
//    RTC_WaitForSynchro();
//    
//    RTC_TimeStruct.RTC_Hours = TOBCD(hour);//时
//    RTC_TimeStruct.RTC_Minutes = TOBCD(min);//分
//    RTC_TimeStruct.RTC_Seconds = TOBCD(sec);//秒
//    RTC_SetTime(RTC_Format_BCD,&RTC_TimeStruct);
//}

//RTC闹钟初始化
void rtc_alarm_init(void)
{
    RTC_AlarmTypeDef RTC_AlarmStruct;
    EXTI_InitTypeDef EXTI_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;
    
    //1.关闭寄存器写保护
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE);
    PWR_BackupAccessCmd(ENABLE);
    
    //关闭RTC的写保护，等待就绪
    RTC_WaitForSynchro();
    
    //2.关闭闹钟
    RTC_AlarmCmd(RTC_Alarm_A, DISABLE);
    
    //3.设置闹钟参数
    RTC_AlarmStruct.RTC_AlarmTime.RTC_H12 = RTC_H12_PM;
    RTC_AlarmStruct.RTC_AlarmTime.RTC_Hours = 0x15;
    RTC_AlarmStruct.RTC_AlarmTime.RTC_Minutes = 0x50;
    RTC_AlarmStruct.RTC_AlarmTime.RTC_Seconds = 0x10;
	
    RTC_AlarmStruct.RTC_AlarmDateWeekDaySel = RTC_AlarmDateWeekDaySel_Date;//日期匹配
    RTC_AlarmStruct.RTC_AlarmDateWeekDay = 0x26;//日期
    RTC_AlarmStruct.RTC_AlarmMask = RTC_AlarmMask_DateWeekDay|RTC_AlarmMask_Hours;//RTC_AlarmMask_None;//不屏蔽任何时间
    RTC_SetAlarm(RTC_Format_BCD,RTC_Alarm_A,&RTC_AlarmStruct);
    
    //4.清除中断标志
    RTC_ClearITPendingBit(RTC_IT_ALRA);
    
    //5.使能闹钟A中断
    RTC_ITConfig(RTC_IT_ALRA, ENABLE);
    
    //6.初始化外部中断和NVIC
    EXTI_InitStruct.EXTI_Line = EXTI_Line17;//外部中断线17
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;//中断模式
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising;//上升沿触发
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;//使能
    EXTI_Init(&EXTI_InitStruct);
    
    NVIC_InitStruct.NVIC_IRQChannel = RTC_Alarm_IRQn;//闹钟中断通道
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0x2;//抢占优先级
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0x2;//响应优先级
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;//使能
    NVIC_Init(&NVIC_InitStruct);
    
    //7.开始闹钟
    RTC_AlarmCmd(RTC_Alarm_A, ENABLE);
}

//闹钟中断处理函数
void RTC_Alarm_IRQHandler(void)
{
    //......
	if(RTC_GetITStatus(RTC_IT_ALRA) == SET)
	{
		PFout(8) = 1;
	}
   
	//清除闹钟中断标志
	RTC_ClearITPendingBit(RTC_IT_ALRA);
	//清除外部中断标志
	EXTI_ClearITPendingBit(EXTI_Line17);
}


