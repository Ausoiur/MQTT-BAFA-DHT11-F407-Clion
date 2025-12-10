#include "led.h"


// //PF9 PF10  P-pin引脚 F组 9号
// //PE13 PE14
// void LED_Config(void)
// {
// 	GPIO_InitTypeDef  GPIO_InitStructure;
// 	//使能GPIO时钟
// 	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF|RCC_AHB1Periph_GPIOE, ENABLE);
//
// 	/* 配置 PF9 and PF10 处于输出推挽模式 */
// 	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //引脚
// 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; //输出模式
// 	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
// 	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
// 	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉
//
// 	//代入初始化
// 	GPIO_Init(GPIOF, &GPIO_InitStructure);
//
// 	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14; //引脚
// 	//重新代入初始化
// 	GPIO_Init(GPIOE, &GPIO_InitStructure);
//
// 	//寄存器
// 	//	/* Set PF9 and PF10 */
// 	//	GPIOF->BSRRL = GPIO_Pin_9 | GPIO_Pin_10;  //输出高电平 ---灭灯
// 	//	/* Reset PF9 and PF10 */
// 	//	GPIOF->BSRRH = GPIO_Pin_9 | GPIO_Pin_10;   //输出低电平 ---亮灯
// 	//给高电平
// 	GPIO_SetBits(GPIOF,  GPIO_Pin_9 | GPIO_Pin_10);
// 	GPIO_SetBits(GPIOE,  GPIO_Pin_13 | GPIO_Pin_14);
// 	//给低电平
// 	//GPIO_ResetBits(GPIOF, GPIO_Pin_9 | GPIO_Pin_10);
// }





// LED声明
LEDPort LEDNum[LEDNums];

//==========================================================
//	函数名称：	LED_Init
//	函数功能：	LED初始化
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void LED_Init(void)
{
    // GPIC外设时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);

    // GPIO模式配置
    GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; //输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉
    GPIO_Init(GPIOF, &GPIO_InitStructure);

    // 默认关闭
    GPIO_SetBits(GPIOF, GPIO_Pin_9 | GPIO_Pin_10);

    // 配置各个LED的GPIO
    LEDNum[0].GPIOx = GPIOF;
    LEDNum[0].GPIO_Pin = GPIO_Pin_9;
    LEDNum[1].GPIOx = GPIOF;
    LEDNum[1].GPIO_Pin = GPIO_Pin_10;
}

//==========================================================
//	函数名称：	LED_State
//	函数功能：	获取LED状态
//	入口参数：	LED_num:LED代号
//	返回参数：	ENABLE：开启    DISABLE：熄灭
//	说明：
//==========================================================
FunctionalState LED_State(LEDNumber LED_num)
{
    return (FunctionalState)GPIO_ReadOutputDataBit(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin);
}

//==========================================================
//	函数名称：	LED_Set
//	函数功能：	设置LED状态
//	入口参数：	LED_num:LED代号     State：设置的状态
//	返回参数：	无
//	说明：
//==========================================================
void LED_Set(LEDNumber LED_num, LEDState State)
{
    if (State == LED_ON)
        GPIO_ResetBits(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin);

    else if (State == LED_OFF)
        GPIO_SetBits(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin);
    // 取反
    else if (GPIO_ReadOutputDataBit(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin))
        GPIO_SetBits(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin);
    else
        GPIO_ResetBits(LEDNum[LED_num].GPIOx, LEDNum[LED_num].GPIO_Pin);

}
