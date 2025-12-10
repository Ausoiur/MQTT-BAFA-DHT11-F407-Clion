#include "iicoled.h"
#include "codetab.h"


void I2C_Configuration(void)
{
	
	GPIO_InitTypeDef  GPIO_InitStruct;
	
	//初始化GPIOA组时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD|RCC_AHB1Periph_GPIOB, ENABLE);

	
	GPIO_InitStruct.GPIO_Pin 	= GPIO_Pin_15;  		//引脚9
	GPIO_InitStruct.GPIO_Mode 	= GPIO_Mode_OUT;	//输出
	GPIO_InitStruct.GPIO_Speed	= GPIO_Speed_50MHz; //速度
	GPIO_InitStruct.GPIO_OType	= GPIO_OType_PP; 	//推挽
	GPIO_InitStruct.GPIO_PuPd	= GPIO_PuPd_UP;  	//上拉
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin 	= GPIO_Pin_10;  		//引脚9
	GPIO_Init(GPIOD,&GPIO_InitStruct);
	
	//空闲
	SCL 	= 1;
	SDA_OUT = 1;	
}

void Iic_Sda_Mode(GPIOMode_TypeDef mode)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
	GPIO_InitStruct.GPIO_Pin 	= GPIO_Pin_10;  		//引脚9
	GPIO_InitStruct.GPIO_Mode 	= mode;	//输出
	GPIO_InitStruct.GPIO_Speed	= GPIO_Speed_50MHz; //速度
	GPIO_InitStruct.GPIO_OType	= GPIO_OType_PP; 	//开漏
	GPIO_InitStruct.GPIO_PuPd	= GPIO_PuPd_UP;  	//上拉
	GPIO_Init(GPIOD,&GPIO_InitStruct);	

}

void Iic_Start(void)
{
	Iic_Sda_Mode(GPIO_Mode_OUT);
	
	//空闲
	SCL 	= 1;
	SDA_OUT = 1;
	delay_us(5);
	
	SDA_OUT = 0;
	delay_us(5);

	//钳住总线 
	SCL 	= 0;
}

void Iic_Stop(void)
{
	Iic_Sda_Mode(GPIO_Mode_OUT);
	SCL 	= 0;
	SDA_OUT = 0;
	
	delay_us(5);
	SCL 	= 1;
	
	delay_us(5);
	
	SDA_OUT = 1;  //总线空闲
}

//等待从机应答信号 1：无效应答 0：有效应答
u8 Iic_Wait_Ack(void)
{
	u8 ack = 0;
	Iic_Sda_Mode(GPIO_Mode_IN);
	
	SCL = 0;
	delay_us(5);
	SCL = 1;
	if(SDA_IN)
	{
		ack = 1;  //无效应答
	}
	else
	{
		ack = 0;  //有效应答
	}
	delay_us(5);
	SCL = 0;
	
	return ack;
}

//接受一个字节代码
u8 Iic_Read_Byte(void)
{
	u8 i,data = 0;
	Iic_Sda_Mode(GPIO_Mode_IN);
	
	SCL = 0;
	for(i=0; i<8; i++)
	{
		delay_us(5);
		SCL = 1;
		if(SDA_IN)
		{
			data |= 1<<(7-i);
		
		}
		delay_us(5);
		SCL = 0;
	}
	return data;

}






//编写代码主机发送一位数据 0 或 1
//发送应答信号 0有效应答  1无效应答
void Iic_Send_Ack(u8 ack)
{
	Iic_Sda_Mode(GPIO_Mode_OUT);
	
	SCL = 0;
	
	if(ack == 1)
	{
		SDA_OUT = 1;
	}
	if(ack == 0)
	{
		SDA_OUT = 0;
	}
	
	delay_us(5);
	
	SCL = 1;
	delay_us(5);
	SCL = 0;
	

}





void Iic_Send_Byte(u8 txd)
{
	u8 i;
	Iic_Sda_Mode(GPIO_Mode_OUT);

	SCL = 0;
	
	for(i=0; i<8; i++)
	{
		//从高往低取出每一位数据
		if(txd & (1<<(7-i)))
		{
			SDA_OUT = 1;
		}
		else
		{
			SDA_OUT = 0;
		}
	
		delay_us(5);
		SCL = 1;
		delay_us(5);
		SCL = 0;
	
	}
	
	
}





void I2C_WriteByte(uint8_t addr,uint8_t data)
{
  
	
	u8 ack;
	//开始信号 
	Iic_Start();

	//发送写设备地址
	Iic_Send_Byte(OLED_ADDRESS);
	ack=Iic_Wait_Ack();
	if(ack == 1)
	{
		printf("ack failure1\n");
		return ;
	}
	
	

	//发送写数据地址
	Iic_Send_Byte(addr);
	ack=Iic_Wait_Ack();
	if(ack == 1)
	{
		printf("ack failure2\n");
		return ;
	}

	
	
	//发送数据
	Iic_Send_Byte(data);
	ack=Iic_Wait_Ack();
	if(ack == 1)
	{
		printf("ack failure3\n");
		return ;
	}
	
	
	Iic_Stop();
	
	
}



void WriteCmd(unsigned char I2C_Command)//写命令
{
	I2C_WriteByte(0x00, I2C_Command);
}

void WriteDat(unsigned char I2C_Data)//写数据
{
	I2C_WriteByte(0x40, I2C_Data);
}

void OLED_Init(void)
{
	delay_ms(100); //这里的延时很重要
	
	WriteCmd(0xAE); //display off
	WriteCmd(0x20);	//Set Memory Addressing Mode	
	WriteCmd(0x10);	//00,水平寻址模式;01、垂直寻址方式;10、页面寻址模式（RESET）;11、无效
	WriteCmd(0xb0);	//Set Page Start Address for Page Addressing Mode,0-7
	WriteCmd(0xc8);	//Set COM Output Scan Direction
	WriteCmd(0x00); //---set low column address
	WriteCmd(0x10); //---set high column address
	WriteCmd(0x40); //--set start line address
	WriteCmd(0x81); //--set contrast control register
	WriteCmd(0xff); //亮度调节 0x00~0xff
	WriteCmd(0xa1); //--set segment re-map 0 to 127
	WriteCmd(0xa6); //--set normal display
	WriteCmd(0xa8); //--set multiplex ratio(1 to 64)
	WriteCmd(0x3F); //
	WriteCmd(0xa4); //0xa4,Output follows RAM content;0xa5,Output ignores RAM content
	WriteCmd(0xd3); //-set display offset
	WriteCmd(0x00); //-not offset
	WriteCmd(0xd5); //--set display clock divide ratio/oscillator frequency
	WriteCmd(0xf0); //--set divide ratio
	WriteCmd(0xd9); //--set pre-charge period
	WriteCmd(0x22); //
	WriteCmd(0xda); //--set com pins hardware configuration
	WriteCmd(0x12);
	WriteCmd(0xdb); //--set vcomh
	WriteCmd(0x20); //0x20,0.77xVcc
	WriteCmd(0x8d); //--set DC-DC enable
	WriteCmd(0x14); //
	WriteCmd(0xaf); //--turn on oled panel
}

void OLED_SetPos(unsigned char x, unsigned char y) //设置起始点坐标
{ 
	WriteCmd(0xb0+y);
	WriteCmd(((x&0xf0)>>4)|0x10);
	WriteCmd((x&0x0f)|0x01);
}

void OLED_Fill(unsigned char fill_Data)//全屏填充
{
	unsigned char m,n;
	for(m=0;m<8;m++)
	{
		WriteCmd(0xb0+m);		//page0-page1
		WriteCmd(0x00);		//low column start address
		WriteCmd(0x10);		//high column start address
		for(n=0;n<128;n++)
			{
				WriteDat(fill_Data);
			}
	}
}

//清屏
void OLED_CLS(void)
{
	OLED_Fill(0x00);
}

//--------------------------------------------------------------
// Prototype      : void OLED_ON(void)
// Calls          : 
// Parameters     : none
// Description    : 将OLED从休眠中唤醒
//--------------------------------------------------------------
void OLED_ON(void)
{
	WriteCmd(0X8D);  //设置电荷泵
	WriteCmd(0X14);  //开启电荷泵
	WriteCmd(0XAF);  //OLED唤醒
}

//--------------------------------------------------------------
// Prototype      : void OLED_OFF(void)
// Calls          : 
// Parameters     : none
// Description    : 让OLED休眠 -- 休眠模式下,OLED功耗不到10uA
//--------------------------------------------------------------
void OLED_OFF(void)
{
	WriteCmd(0X8D);  //设置电荷泵
	WriteCmd(0X10);  //关闭电荷泵
	WriteCmd(0XAE);  //OLED休眠
}

//--------------------------------------------------------------
// Prototype      : void OLED_ShowChar(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
// Calls          : 
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); ch[] -- 要显示的字符串; TextSize -- 字符大小(1:6*8 ; 2:8*16)
// Description    : 显示codetab.h中的ASCII字符,有6*8和8*16可选择
//--------------------------------------------------------------
void OLED_ShowStr(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
{
	unsigned char c = 0,i = 0,j = 0;
	switch(TextSize)
	{
		case 1:
		{
			while(ch[j] != '\0')
			{
				c = ch[j] - 32;
				if(x > 126)
				{
					x = 0;
					y++;
				}
				OLED_SetPos(x,y);
				for(i=0;i<6;i++)
					WriteDat(F6x8[c][i]);
				x += 6;
				j++;
			}
		}break;
		case 2:
		{
			while(ch[j] != '\0')
			{
				c = ch[j] - 32;
				if(x > 120)
				{
					x = 0;
					y++;
				}
				OLED_SetPos(x,y);
				for(i=0;i<8;i++)
					WriteDat(F8X16[c*16+i]);
				OLED_SetPos(x,y+1);
				for(i=0;i<8;i++)
					WriteDat(F8X16[c*16+i+8]);
				x += 8;
				j++;
			}
		}break;
	}
}

//--------------------------------------------------------------
// Prototype      : void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
// Calls          : 
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); N:汉字在codetab.h中的索引
// Description    : 显示codetab.h中的汉字,16*16点阵
//--------------------------------------------------------------
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
{
	unsigned char wm=0;
	unsigned int  adder=32*N;
	OLED_SetPos(x , y);
	for(wm = 0;wm < 16;wm++)
	{
		WriteDat(F16x16[adder]);
		adder += 1;
	}
	OLED_SetPos(x,y + 1);
	for(wm = 0;wm < 16;wm++)
	{
		WriteDat(F16x16[adder]);
		adder += 1;
	}
}

//--------------------------------------------------------------
// Prototype      : void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]);
// Calls          : 
// Parameters     : x0,y0 -- 起始点坐标(x0:0~127, y0:0~7); x1,y1 -- 起点对角线(结束点)的坐标(x1:1~128,y1:1~8)
// Description    : 显示BMP位图
//--------------------------------------------------------------
void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[])
{
	unsigned int j=0;
	unsigned char x,y;

  if(y1%8==0)
		y = y1/8;
  else
		y = y1/8 + 1;
	for(y=y0;y<y1;y++)
	{
		OLED_SetPos(x0,y);
    for(x=x0;x<x1;x++)
		{
			WriteDat(BMP[j++]);
		}
	}
}

