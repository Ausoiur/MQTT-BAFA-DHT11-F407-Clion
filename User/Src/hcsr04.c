#include "hcsr04.h"

//PB6--TRIG--输出   PE6--ECHO--输入
int16_t Hcsr04_GetDistance(void)
{
	uint16_t time=0;

	GPIO_InitTypeDef  GPIO_InitStructure;
	//使能GPIO时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB|RCC_AHB1Periph_GPIOE, ENABLE);

	/* 配置 PF9 and PF10 处于输出推挽模式 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; //引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; //输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉

	//代入初始化
	GPIO_Init(GPIOB, &GPIO_InitStructure);


	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN; //输入模式
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL; //不拉

	//重新代入初始化
	GPIO_Init(GPIOE, &GPIO_InitStructure);

	//空闲信号
	PBout(6)=0;
	delay_ms(100);
	//开始信号
	PBout(6)=1;
	delay_us(15);
	PBout(6)=0;

	//等待低电平结束 高电平到来
	time=0;
	while(PEin(6) == 0)
	{
		delay_us(1);
		time++;  //超时处理
		if(time>23500)
		{
			return -1;
		}
	}
	//高电平
	time=0;
	while(PEin(6) == 1)
	{
		delay_us(9);
		time++;  //累计误差
	}

	return time*3/2;  //每个time 3mm

}
