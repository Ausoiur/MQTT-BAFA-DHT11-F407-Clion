#include "key.h"
#include "delay.h"



static uint8_t key_read = 0;      /* 按键值 */
static uint8_t key_read_lsat = 0; /* 上一次按键值 */



//PA0 PE2 PE3 PE4
void Key_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA|RCC_AHB1Periph_GPIOE,ENABLE);
	
	
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN; //输入模式
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL; //不拉

	GPIO_Init(GPIOA,&GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4;
	GPIO_Init(GPIOE,&GPIO_InitStruct);
}

uint8_t Key_Scan(void)
{
	uint8_t key_num=0; //键值


	if(KEY0==0){delay_ms(10);if(KEY0==0){while(KEY0==0);delay_ms(10);key_num=1;}}
	if(KEY1==0){delay_ms(10);if(KEY1==0){while(KEY1==0);delay_ms(10);key_num=2;}}
	if(KEY2==0){delay_ms(10);if(KEY2==0){while(KEY2==0);delay_ms(10);key_num=3;}}
	if(KEY3==0){delay_ms(10);if(KEY3==0){while(KEY3==0);delay_ms(10);key_num=4;}}

	return key_num;

}


/*
函数功能：按键 外部中断初始化
参    数：
返回值  ：
版    权：
日    期：
*/
void Key_EXTI_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStruct;
	EXTI_InitTypeDef EXTI_InitStruct;

	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.时钟使能 + GPIO初始化
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA|RCC_AHB1Periph_GPIOE,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE); //+1

	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN; //输入模式
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL; //不拉

	GPIO_Init(GPIOA,&GPIO_InitStruct);

	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4;
	GPIO_Init(GPIOE,&GPIO_InitStruct);

	//2.挂载外部中断线
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA, EXTI_PinSource0);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource2);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource3);
	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource4);

	//3.外部中断参数
	EXTI_InitStruct.EXTI_Line=EXTI_Line0|EXTI_Line2|EXTI_Line3|EXTI_Line4;
	EXTI_InitStruct.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger=EXTI_Trigger_Falling; //下降沿
	EXTI_InitStruct.EXTI_LineCmd=ENABLE;
	//代入初始化
	EXTI_Init(&EXTI_InitStruct);

	//4.嵌套向量中断控制器
	NVIC_InitStruct.NVIC_IRQChannel=EXTI0_IRQn; //不能或
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel=EXTI2_IRQn; //不能或
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel=EXTI3_IRQn; //不能或
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);

	NVIC_InitStruct.NVIC_IRQChannel=EXTI4_IRQn; //不能或
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);
}





/*********************************************************
函数名称：Key_Loop_5ms
函数功能：按键值检测
入口参数：无
返回结果：无
函数说明：定时器5ms调用一次，消抖
**********************************************************/
void Key_Loop_5ms(void)
{
	static uint8_t count = 0;
	count++;

	if (count >= 3) /* 消抖时间（15ms） */
	{
		count = 0;
		key_read_lsat = key_read; /* 保存上次按键值 */

		if (!KEY1_READ)
			key_read = 1; /* 按键1按下 */
		else if (!KEY2_READ)
			key_read = 2; /* 按键2按下 */
		else
			key_read = 0;
	}
}


/*********************************************************
函数名称：Key_GetNum
函数功能：获取按键值
入口参数：无
返回结果：按键值
函数说明：
**********************************************************/
uint8_t Key_GetNum(void)
{
	// if (!key_read_lsat)
	//     return key_read; /* 检测按键按下动作 */

	if (!key_read)
		return key_read_lsat; /* 检测按键抬起动作 */

	return 0;
}



