#include "dht11.h"


//PG9
void Dht11_InputConfig(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	//使能GPIO时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG, ENABLE);

	/* 配置 PF9 and PF10 处于输出推挽模式 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN; //输出模式
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉

	//代入初始化
	GPIO_Init(GPIOG, &GPIO_InitStructure);
}

void Dht11_OUTConfig(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	//使能GPIO时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; //输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; //驱动能力
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; //不拉
	//代入初始化
	GPIO_Init(GPIOG, &GPIO_InitStructure);
}

int8_t DHT11_ReadByte(void)
{
	int8_t data=0;
	uint8_t i=0;
	uint16_t time=0;

	for(i=0;i<8;i++)
	{
		//到4号点
		//继续到5号点
		time=0;
		//while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9) == 0)
		while(PGin(9) == 0)
		{
			delay_us(1);
			time++;
			if(time>1000)
			{
				return -1;
			}
		}
		//延时一段时间看是否 还是高电平---数据1
		delay_us(40);
		if(PGin(9) == 1)
		{
			data|=1<<(7-i); //对应位置1

			while(PGin(9) == 1) //进入下一个数据
			{
				delay_us(1);
				time++;
				if(time>1000)
				{
					return -2;
				}
			}
		}
		else
		{

		}

	}

	return data;
}


int8_t DHT11_GetData(int8_t *humi,int8_t *temp,int8_t *humip,int8_t *tempip)
{
	uint16_t time=0;
	int8_t buf[5]={0};
	uint8_t i=0;
	//空闲信号
	Dht11_OUTConfig(); //输出模式
	PGout(9)=1; //位带操作输出高电平
	delay_ms(100);
	//开始信号
	PGout(9)=0; //位带操作输出低电平
	delay_ms(20);
	PGout(9)=1; //位带操作输出高电平
	delay_us(30);

	//响应信号
	Dht11_InputConfig();
	time=0;
	while(PGin(9) == 1) //1~2号点
	{
		delay_us(1);
		time++;
		if(time>1000)
		{
			return -1;
		}
	}

	time=0;
	while(PGin(9) == 0) //2~3号点
	{
		delay_us(1);
		time++;
		if(time>1000)
		{
			return -2;
		}
	}

	time=0;
	while(PGin(9) == 1) //3~4号点
	{
		delay_us(1);
		time++;
		if(time>1000)
		{
			return -3;
		}
	}
	//到4号点

	for(i=0;i<5;i++) //读取5个字节数据
	{
		buf[i]=DHT11_ReadByte();
	}

	//校验和
	if(buf[4]==buf[0]+buf[1]+buf[2]+buf[3])
	{
		*humi=buf[0]; //湿度整数
		*temp=buf[2]; //温度整数
		*humip=buf[1]; //湿度小数
		*tempip=buf[3]; //温度小数
		return 0;
	}
	else
	{
		return -4;
	}

}