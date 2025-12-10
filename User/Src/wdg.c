#include "wdg.h"

//32KHz
void Iwdg_Config(uint16_t Reload)
{
	//1.写使能
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	//IWDG->KR = 0x5555;
	
	//2. 预分频  32分频
	IWDG_SetPrescaler(IWDG_Prescaler_32);
	
	//3.设置装载值
	IWDG_SetReload(Reload);  //IWDG_SetReload(3000);
	
	//4.启动
	IWDG_Enable();
	//IWDG->KR = 0xCCCC;
	
	//5.喂一次
	IWDG_ReloadCounter();
	//IWDG->KR = 0xAAAA;

}

//窗口看门狗初始化
void Wwdg_Config(void)
{
	NVIC_InitTypeDef  NVIC_InitStruct;
	//1.时钟使能
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ENABLE);
	
	//2.设置预分频
	WWDG_SetPrescaler(WWDG_Prescaler_8);
	
	//3.设置窗口值
	WWDG_SetWindowValue(100);
	
	

	//4.使能 并装载
	WWDG_Enable(127);
	
	//NVIC
	NVIC_InitStruct.NVIC_IRQChannel=WWDG_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	
	
	//开 提前唤醒中断
	WWDG_EnableIT();
	WWDG_ClearFlag();	
	
}

//中断服务函数
void WWDG_IRQHandler(void)
{
	if(WWDG_GetFlagStatus() == SET)
	{
		WWDG_SetCounter(127); //喂狗
	}
	WWDG_ClearFlag();
}




