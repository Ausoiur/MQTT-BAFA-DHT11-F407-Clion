#include "tim.h"

//APB1总线  定时器频率84MHz
void Tim6_Config(void)
{
	NVIC_InitTypeDef  NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
	//1.使能时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
	
	//2.时基初始化  定时1s
	TIM_TimeBaseInitStruct.TIM_Prescaler=8400-1;//预分频 <65535  1ms--10次 PSC
	TIM_TimeBaseInitStruct.TIM_Period=20000-1;//周期 计数次数 <65535  ARR
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//递增计数
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;//不分频
	//代入初始化
	TIM_TimeBaseInit(TIM6, &TIM_TimeBaseInitStruct);
	
	//3.开定时器中断
	TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
	
	//4.NVIC
	NVIC_InitStruct.NVIC_IRQChannel=TIM6_DAC_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	
	//5.定时器使能
	TIM_Cmd(TIM6, ENABLE);
}

//中断服务函数
void TIM6_DAC_IRQHandler(void)
{
	//判断中断是否真的产生
	if(TIM_GetITStatus(TIM6, TIM_IT_Update) == SET)
	{
		
		GPIO_ToggleBits(GPIOF,GPIO_Pin_8); //蜂鸣器

	}
	//清除中断标记位
	TIM_ClearITPendingBit(TIM6,TIM_IT_Update);
}

//400ms
void Tim7_Config(void)
{
	NVIC_InitTypeDef  NVIC_InitStruct;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
	//1.
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);
	
	//2.
	TIM_TimeBaseInitStruct.TIM_Prescaler=8400-1;//84MHz/8400=10000Hz  1ms 10次
	TIM_TimeBaseInitStruct.TIM_Period=100-1; //周期次数
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	
	TIM_TimeBaseInit(TIM7, &TIM_TimeBaseInitStruct);
	//3.
	TIM_ITConfig(TIM7, TIM_IT_Update, ENABLE);
	
	//4.
	NVIC_InitStruct.NVIC_IRQChannel=TIM7_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=1;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	
	//5.
	TIM_Cmd(TIM7, ENABLE);
}

// void TIM7_IRQHandler(void)
// {
// 	// 静态变量，用于状态保持
// 	static uint16_t blink_counter = 0; // 500ms 闪烁计数器
// 	static uint8_t blink_state = 0;    // 闪烁状态 (0=灭, 1=亮)
//
// 	static int16_t breath_val = 0;   // 呼吸灯PWM值 (0-800)
// 	static int8_t breath_dir = 1;      // 呼吸方向 (1=增, -1=减)
//
// 	if(TIM_GetITStatus(TIM7, TIM_IT_Update) == SET)
// 	{
// 		// --- 逻辑 1: 500ms 闪烁定时器 ---
// 		blink_counter++;
// 		if (blink_counter >= 50) // 50 * 10ms = 500ms
// 		{
// 			blink_counter = 0;
// 			blink_state = !blink_state; // 切换闪烁状态
// 		}
//
// 		// --- 逻辑 2: 呼吸灯PWM值计算 ---
// 		// (每 10ms 更新一次)
// 		if (breath_dir == 1)
// 		{
// 			// 每次增加 8 (800/8 = 100步)，大约 1s 呼吸一次
// 			breath_val += 8;
// 			if (breath_val >= 800)
// 			{
// 				breath_val = 800;
// 				breath_dir = -1;
// 			}
// 		}
// 		else
// 		{
// 			breath_val -= 8;
// 			if (breath_val <= 0)
// 			{
// 				breath_val = 0;
// 				breath_dir = 1;
// 			}
// 		}
//
// 		// --- 逻辑 3: 应用状态到LED ---
//
// 		// PF9 (温度) - (使用 TIM14 PWM)
// 		if (g_temp > threshold_temp)
// 		{
// 			// 状态: 闪烁
// 			if (blink_state)
// 				TIM_SetCompare1(TIM14, 800); // 亮 (占空比 100%)
// 			else
// 				TIM_SetCompare1(TIM14, 0);   // 灭 (占空比 0%)
// 		}
// 		else
// 		{
// 			// 状态: 呼吸
// 			TIM_SetCompare1(TIM14, breath_val);
// 		}
//
// 		// PE13 (湿度) - (*** 修改这里 ***)
// 		if (g_humi > threshold_humi)
// 		{
// 			// 状态: 闪烁 (使用 TIM1_CH3)
// 			if (blink_state)
// 				TIM_SetCompare3(TIM1, 800); // 亮 (占空比 100%)
// 			else
// 				TIM_SetCompare3(TIM1, 0);   // 灭 (占空比 0%)
// 		}
// 		else
// 		{
// 			// 状态: 呼吸 (使用 TIM1_CH3)
// 			TIM_SetCompare3(TIM1, breath_val);
// 		}
// 	}
// 	TIM_ClearITPendingBit(TIM7, TIM_IT_Update);
// }

//呼吸灯 PF9 -- TIM14-CH1
void LED0_PWMConfig(void)
{
	TIM_OCInitTypeDef  TIM_OCInitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.时钟使能
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM14, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
	
	//2.引脚复用
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF;//复用模式
	GPIO_InitStruct.GPIO_OType=GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_High_Speed;
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL;
	
	GPIO_Init(GPIOF,&GPIO_InitStruct);
	//引脚复用到什么功能
	GPIO_PinAFConfig(GPIOF, GPIO_PinSource9,GPIO_AF_TIM14);

	//3.时基初始化
	TIM_TimeBaseInitStruct.TIM_Prescaler=84-1;
	TIM_TimeBaseInitStruct.TIM_Period=800-1;
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;

	TIM_TimeBaseInit(TIM14,&TIM_TimeBaseInitStruct);
	
	//4.定时器通道初始化
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM2;
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse=0; //CCR
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_Low; //TIM_OCPolarity_High
	
	TIM_OC1Init(TIM14, &TIM_OCInitStruct);
	
	//5.外设预装载寄存器
	TIM_OC1PreloadConfig(TIM14, TIM_OCPreload_Enable);
	
	//6.定时器使能
	TIM_Cmd(TIM14, ENABLE);
	
}

// 修改：呼吸灯 PE13 -- TIM1-CH3
void LED1_PWMConfig(void)
{
	TIM_OCInitTypeDef  TIM_OCInitStruct;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	GPIO_InitTypeDef  GPIO_InitStruct;

	// 1. 时钟使能 (TIM1 在 APB2, GPIOE 在 AHB1)
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE); // 注意这里是 APB2
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

	// 2. 引脚复用配置 PE13
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF; // 复用模式
	GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;

	GPIO_Init(GPIOE, &GPIO_InitStruct);

	// 引脚复用到 TIM1 (AF1)
	GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_TIM1);

	// 3. 时基初始化
	// TIM1 是 APB2 总线，时钟 168MHz
	// 168MHz / 168 = 1MHz 计数频率
	TIM_TimeBaseInitStruct.TIM_Prescaler = 168 - 1;
	TIM_TimeBaseInitStruct.TIM_Period = 800 - 1; // PWM频率 1250Hz
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	// 高级定时器特有参数 (设为0即可)
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;

	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStruct);

	// 4. 定时器通道初始化 (使用通道 3)
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM2; // 保持与 LED0 相同的 PWM 模式
	TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
	// 高级定时器互补输出状态 (不使用互补，Disable)
	TIM_OCInitStruct.TIM_OutputNState = TIM_OutputNState_Disable;
	TIM_OCInitStruct.TIM_Pulse = 0; // CCR
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_Low; // 保持与 LED0 相同极性
	// 高级定时器空闲状态 (设为高电平，即灭灯)
	TIM_OCInitStruct.TIM_OCIdleState = TIM_OCIdleState_Set;

	TIM_OC3Init(TIM1, &TIM_OCInitStruct); // 初始化通道 3

	// 5. 外设预装载寄存器
	TIM_OC3PreloadConfig(TIM1, TIM_OCPreload_Enable);

	// 6. 开启高级定时器的 PWM 主输出
	TIM_CtrlPWMOutputs(TIM1, ENABLE);

	// 7. 定时器使能
	TIM_Cmd(TIM1, ENABLE);
}

//==========================================================
//	函数名称：	Timer2_Init
//	函数功能：	初始化定时器2
//	入口参数：	无
//	返回参数：	无
//	说明：      设定为1ms中断1次
//==========================================================
void Timer2_Init(void)
{
	// 开启时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

	// 选择时基单元的时钟
	TIM_InternalClockConfig(TIM2);

	// 配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period = 1000 - 1;
	TIM_TimeBaseInitStruct.TIM_Prescaler = SystemCoreClock / 1000 / 1000 - 1;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStruct);

	// 清除TIM2的挂起标志
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);

	// 使能中断
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

	// 配置NVIC
	// 优先级分组
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// NVIC初始化
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStruct);

	// 启动定时器
	TIM_Cmd(TIM2, ENABLE);
}

//==========================================================
//	函数名称：	TIM2_IRQHandler
//	函数功能：	定时器2中断函数，中断间隔1ms
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET) /* 判断中断标志位 */
	{
		TIM2_IRQHandler_Loop();                     /* 中断回调函数，中断间隔1ms */
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update); /* 清除标志位 */
	}
}
