#include "myspi.h"

#define CS PBout(14)


//SCK--PB3 MOSI--PB5  MISO--PB4 NSS--PB14(不需要)
void MySPI_Config(void)
{
	SPI_InitTypeDef  SPI_InitStruct;
	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.时钟使能
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	
	//2.SPI引脚初始化复用模式   片选引脚输出模式
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用模式
	GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽
	GPIO_InitStruct.GPIO_Speed=GPIO_High_Speed;
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_UP;
	
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_14;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_OUT; //输出模式
	
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//复用到对应功能
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource3,GPIO_AF_SPI1);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource4,GPIO_AF_SPI1);
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource5,GPIO_AF_SPI1);
	
	//3.SPI初始化
	SPI_InitStruct.SPI_Direction=SPI_Direction_2Lines_FullDuplex; //全双工
	SPI_InitStruct.SPI_Mode=SPI_Mode_Master; //主机
	SPI_InitStruct.SPI_DataSize=SPI_DataSize_8b;//8位数据
	SPI_InitStruct.SPI_CPOL=SPI_CPOL_Low; //极性 低电平
	SPI_InitStruct.SPI_CPHA=SPI_CPHA_1Edge; //相位 0
	SPI_InitStruct.SPI_NSS=SPI_NSS_Soft; //软件 代码控制片选
	SPI_InitStruct.SPI_BaudRatePrescaler=SPI_BaudRatePrescaler_16; //分频 84/16 84/32
	SPI_InitStruct.SPI_FirstBit=SPI_FirstBit_MSB;
	SPI_InitStruct.SPI_CRCPolynomial=7;
	
	SPI_Init(SPI1, &SPI_InitStruct);
	
	//4.使能
	SPI_Cmd(SPI1, ENABLE);
}

//交换数据
uint8_t sFLASH_SendByte(uint8_t byte)
{
  /*!< Loop while DR register in not emplty */
  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);

  /*!< Send byte through the SPI1 peripheral */
  SPI_I2S_SendData(SPI1, byte);

  /*!< Wait to receive a byte */
  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);

  /*!< Return the byte read from the SPI bus */
  return SPI_I2S_ReceiveData(SPI1);
}

//获取制造商ID和芯片id
uint16_t W25Q128_ReadDeviceID(void)
{
	uint16_t Id=0;
	//1.先片选
	CS=0;
	
	//2.发送获取ID的指令 0x90
	sFLASH_SendByte(0x90);
	
	//3.发送厂家id所在地址 0x000000; //24位
	sFLASH_SendByte(0x00);
	sFLASH_SendByte(0x00);
	sFLASH_SendByte(0x00);
	
	//4.读取厂家id
	Id =sFLASH_SendByte(0xFF)<<8;
	Id|=sFLASH_SendByte(0xFF);
	
	//5.取消片选
	CS=1;
	
	return Id;
}

//写使能
void W25Q128_WriteEnable(void)
{
	//先片选
	CS=0;
	
	//2.发送获取ID的指令 0x06
	sFLASH_SendByte(0x06);	
	
	//取消片选
	CS=1;
}

//写禁止
void W25Q128_WriteDisable(void)
{
	//先片选
	CS=0;
	
	//2.发送获取ID的指令 0x04
	sFLASH_SendByte(0x04);	
	
	//取消片选
	CS=1;
}

//读取状态寄存器1
uint8_t   W25Q128_ReadStatus1(void)
{
	uint8_t Status=0;
	//先片选
	CS=0;
	
	//2.发送获取ID的指令 0x05
	sFLASH_SendByte(0x05);	
	
	//读取数据
	Status=sFLASH_SendByte(0xFF);	
	
	//取消片选
	CS=1;
	
	return Status;
}





//扇区擦除
void W25Q128_SectorErasure(uint32_t Addr)
{
	//先写使能
	W25Q128_WriteEnable();
	delay_ms(1);
	//先片选
	CS=0;
	
	//2.发送获取ID的指令 0x20
	sFLASH_SendByte(0x20);	
	
	//发送要擦除的起始地址
	sFLASH_SendByte((Addr& 0xFF0000) >>16); //16~23号位
	sFLASH_SendByte( (Addr& 0xFF00) >>8);  //8~15号位
	sFLASH_SendByte( Addr & 0xFF);  //0~7号位
	
	//取消片选
	CS=1;
	//等待空闲 （不忙）
	while( W25Q128_ReadStatus1() & 0x01); //对应位判断
	
	//写禁止
	W25Q128_WriteDisable();
	
}


/*
函数功能：页编程 页写
参    数：Addr--写地址 buf--写入的内容  len--写入的字节数 <256
返回值  ：无
版    权：zyx
日    期：2025年11月10日10:46:59
*/
void W25Q128_PageWrite(uint32_t Addr,uint8_t* buf,uint8_t len)
{
	uint8_t i=0;
	
	//先写使能
	W25Q128_WriteEnable();
	delay_ms(1);

//	//扇区擦除 (有问题，不能在此处擦除)
//	W25Q128_SectorErasure(Addr); //注意扇区起始地址
	
	//片选
	CS=0;
	
	//指令代码 0x02
	sFLASH_SendByte(0x02);
	
	//发送24位地址
	sFLASH_SendByte((Addr& 0xFF0000) >>16); //16~23号位
	sFLASH_SendByte( (Addr& 0xFF00) >>8);  //8~15号位
	sFLASH_SendByte( Addr & 0xFF);  //0~7号位

	//循环发送数据
	for(i=0;i<len;i++)
	{
		sFLASH_SendByte(buf[i]);
	}
	
	//取消片选
	CS=1;
	
	//等待空闲 （不忙）
	while( W25Q128_ReadStatus1() & 0x01); //对应位判断
	
	//写禁止
	W25Q128_WriteDisable();
}


/*
函数功能：读取数据
参    数：Addr--读取的地址 buf--存储读取的内容  len--希望读取的字节数
返回值  ：无
版    权：zyx
日    期：2025年11月10日10:46:59
*/

void W25Q128_ReadData(uint32_t Addr,uint8_t* buf,uint8_t len)
{
	uint8_t i=0;
	//先片选
	CS=0;
	
	//2.发送获取ID的指令 0x03
	sFLASH_SendByte(0x03);	
	
	//发送要读取的起始地址
	sFLASH_SendByte((Addr& 0xFF0000) >>16); //16~23号位
	sFLASH_SendByte( (Addr& 0xFF00) >>8);  //8~15号位
	sFLASH_SendByte( Addr & 0xFF);  //0~7号位
	
	for(i=0;i<len;i++)
	{
		buf[i]=sFLASH_SendByte(0xFF); //接收数据
	}
	

	//取消片选
	CS=1;
}

