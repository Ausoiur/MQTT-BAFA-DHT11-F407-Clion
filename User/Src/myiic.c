#include "myiic.h"

#define IIC_RCCAHB1   RCC_AHB1Periph_GPIOB
#define SDA_GPIOX   GPIOB
#define SCL_GPIOX   GPIOB

#define SDA_PIN   GPIO_Pin_9
#define SCL_PIN   GPIO_Pin_8

#define IIC_SCL     PBout(8)
#define IIC_SDAIN   PBin(9)
#define IIC_SDAOUT  PBout(9)

//SCL--PB8  SDA--PB9
void MyIIC_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	//使能GPIO时钟
	RCC_AHB1PeriphClockCmd(IIC_RCCAHB1, ENABLE);

	/* 配置 PF9 and PF10 处于输出推挽模式 */
	GPIO_InitStructure.GPIO_Pin = SDA_PIN; //引脚 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; //输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉
	
	GPIO_Init(SDA_GPIOX, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = SCL_PIN; //引脚 
	GPIO_Init(SCL_GPIOX, &GPIO_InitStructure);
	
	//空闲都是高电平
	GPIO_SetBits(SDA_GPIOX,SDA_PIN);
	GPIO_SetBits(SCL_GPIOX,SCL_PIN);
}

void MyIIC_SDA(GPIOMode_TypeDef SDA_Mode)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	//使能GPIO时钟
	RCC_AHB1PeriphClockCmd(IIC_RCCAHB1, ENABLE);

	/* 配置 PF9 and PF10 处于输出推挽模式 */
	GPIO_InitStructure.GPIO_Pin = SDA_PIN; //引脚 
	GPIO_InitStructure.GPIO_Mode = SDA_Mode; //输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉
	
	GPIO_Init(SDA_GPIOX, &GPIO_InitStructure);

}

//开始信号
void MyIIC_Start(void)
{
	//空闲信号
	MyIIC_SDA(GPIO_Mode_OUT);
	IIC_SCL=1;
	IIC_SDAOUT=1;
	delay_us(5);
	
	IIC_SDAOUT=0;
	delay_us(2);
	
	IIC_SCL=0;
  delay_us(2);
}

//IIC停止信号
void MyIIC_Stop(void)
{
	//空闲信号
	MyIIC_SDA(GPIO_Mode_OUT);
	IIC_SCL=0;
	IIC_SDAOUT=0;
	delay_us(2);
	
	IIC_SCL=1;
	IIC_SDAOUT=0;
	delay_us(2);
	IIC_SDAOUT=1;
	delay_us(2);
	
	IIC_SCL=0;
}

//发送数据
void MyIIC_SendByte(uint8_t data)
{
	uint8_t i=0;
	MyIIC_SDA(GPIO_Mode_OUT); //输出模式
	
	for(i=0;i<8;i++)
	{
		//先准备数据
		IIC_SCL=0;
		delay_us(2);
		
		if(data&0x80) //判断的最高位
		{
			IIC_SDAOUT=1;
		}
		else
		{
			IIC_SDAOUT=0;
		}
		delay_us(2);
		IIC_SCL=1; //数据发送阶段
		data<<=1;   //data=data<<1;
		delay_us(3);
	
	}
	
	IIC_SCL=0; //防止出现起始信号 和 停止信号
}

//接收数据
uint8_t MyIIC_RecvByte(void)
{
	uint8_t i=0;
	uint8_t data=0;
	MyIIC_SDA(GPIO_Mode_IN); //输入模式
	
	for(i=0;i<8;i++)
	{
		IIC_SCL=0;//让对面准备数据
		delay_us(3);
		
		IIC_SCL=1; //让对面把数据发过来
		delay_us(3);
		if(IIC_SDAIN == 1)
		{
			data|=1<<(7-i);
		}
		delay_us(2);
	}
	
	IIC_SCL=0;
	return data;
}
	

//接收应答  主机发送数据才会产生接收应答
uint8_t MyIIC_WaitAck(void)
{
		uint8_t ack=0;
		MyIIC_SDA(GPIO_Mode_IN); //输入模式
	
		IIC_SCL=0;//让对面准备应答
		delay_us(3);	
		
		IIC_SCL=1; //让对面把应答发过来
		delay_us(3);
		if(IIC_SDAIN == 1)
		{
			ack=1;
		}
		else
		{
			ack=0;
		}
		IIC_SCL=0;
		return ack;
}

//发送应答 主机接收到数据  主动给对面应答
void MyIIC_SendAck(uint8_t ack)
{
		MyIIC_SDA(GPIO_Mode_OUT); //输出模式

		//先准备应答
		IIC_SCL=0;
		delay_us(2);
		if(ack==1) //判断的最高位
		{
			IIC_SDAOUT=1;
		}
		else
		{
			IIC_SDAOUT=0;
		}
		delay_us(2);
		IIC_SCL=1; //应答发送阶段
		delay_us(3);
		
		IIC_SCL=0;	
}


