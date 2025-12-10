
#include "usart.h"

int fputc(int ch, FILE *f)
{


  /* Loop until the end of transmission */
  while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
  {}

  /* Place your implementation of fputc here */
  /* e.g. write a character to the USART */
  USART_SendData(USART1, (uint8_t) ch);

  return ch;
}

uint8_t Sendbuf[SEND_LEN]={0};
uint8_t Recvbuf[RECV_LEN]={0};
uint8_t Recvflag=0;

//PA9--TX PA10--RX
void Uart1_Config(uint32_t BaudRate)
{
	NVIC_InitTypeDef  NVIC_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.使能时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);

	//2.GPIO复用
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9|GPIO_Pin_10; //引脚
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF; //复用模式
	GPIO_InitStruct.GPIO_OType=GPIO_OType_PP; //推挽模式
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_100MHz; //输出速度
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL;

	GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1);

	//3.串口参数初始化
	USART_InitStruct.USART_BaudRate=BaudRate; //波特率
	USART_InitStruct.USART_WordLength=USART_WordLength_8b; //字长
	USART_InitStruct.USART_StopBits=USART_StopBits_1; //停止位
	USART_InitStruct.USART_Parity=USART_Parity_No; //无 校验位
	USART_InitStruct.USART_Mode=USART_Mode_Rx|USART_Mode_Tx; //收发模式
	USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None; //无 硬件流控
	USART_Init(USART1,&USART_InitStruct);

	// 4.开串口的  接收中断
	USART_Cmd(USART1, ENABLE);
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);
	//5.NVIC
	NVIC_InitStruct.NVIC_IRQChannel=USART1_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=2;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;

	NVIC_Init(&NVIC_InitStruct);

	// USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
	// USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);

	//6.串口使能
	USART_Cmd(USART1, ENABLE);
}

//PB10--TX PB11--RX
void Uart3_Config(uint32_t BaudRate)
{
	//GPIO端口设置
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); //使能GPIOA时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);//使能USART3时钟

	//USART3端口配置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_10; //GPIOB10与GPIOB11
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    //速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化B10，PB11
	//串口3对应引脚复用映射
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_USART3); //GPIOB11复用为USART3
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_USART3); //GPIOB10复用为USART3
	//USART3 初始化设置
	USART_InitStructure.USART_BaudRate = BaudRate;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;    //收发模式
	USART_Init(USART3, &USART_InitStructure); //初始化串口3

	USART_ClearFlag(USART3, USART_FLAG_TC);

	USART_Cmd(USART3, ENABLE);
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启相关中断
	USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);

	//Usart1 NVIC 配置
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;//串口3中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;        //子优先级1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;            //IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);    //根据指定的参数初始化VIC寄存器、
	USART_Cmd(USART3, ENABLE);  //使能串11
}



//==========================================================
//	函数名称：	USART1_IRQHandler
//	函数功能：	串口1收发中断
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void USART1_IRQHandler(void)
{
	if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) /* 串口1接收中断 */
	{
		USART1_IRQHandler_Callback(USART_ReceiveData(USART1), RESET); /* 返回数据 */
		USART_ClearFlag(USART1, USART_FLAG_RXNE);                     /* 清除中断标志位 */
	}

	if (USART_GetITStatus(USART1, USART_IT_IDLE) != RESET) /* 数据帧接收完毕，串口1空闲中断 */
	{
		USART1_IRQHandler_Callback(USART_ReceiveData(USART1), SET); /* 返回接收完毕信号 */
		USART_ClearFlag(USART1, USART_IT_IDLE);                     /* 清除中断标志位 */
	}
}

//==========================================================
//	函数名称：	USART2_IRQHandler
//	函数功能：	串口2收发中断
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void USART3_IRQHandler(void)
{
	if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) /* 串口2接收中断 */
	{
		USART3_IRQHandler_Callback(USART_ReceiveData(USART3), RESET); /* 返回数据 */
		USART_ClearFlag(USART3, USART_FLAG_RXNE);                     /* 清除中断标志位 */
	}

	if (USART_GetITStatus(USART3, USART_IT_IDLE) != RESET) /*  数据帧接收完毕，串口2空闲中断 */
	{
		USART3_IRQHandler_Callback(USART_ReceiveData(USART3), SET); /* 返回接收完毕信号 */
		USART_ClearFlag(USART3, USART_IT_IDLE);                     /* 清除中断标志位 */
	}
}





//发送字符串函数
void Send_String(USART_TypeDef* USARTx,char *str)
{
	while(*str)
	{

		while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
		{}

		USART_SendData(USARTx, (uint16_t )*str);//发送字符给串口
		//delay_ms(1);
		str++;
	}
}


/*
************************************************************
*	函数名称：	UsartPrintf
*	函数功能：	格式化打印
*	入口参数：	USARTx：串口组
*				fmt：不定长参
*	返回参数：	无
*	说明：
************************************************************
*/
void UsartPrintf(USART_TypeDef *USARTx, char *fmt, ...)
{
	uint8_t Buf[USART_BUF_SIZE]; /* 接收输入变量数组，如果数组不够大，可以修改一下 */
	va_list ap;
	uint8_t *pStr = Buf;

	va_start(ap, fmt);
	vsnprintf((char *)Buf, sizeof(Buf), fmt, ap);
	va_end(ap);

	while (*pStr != 0)
	{
		while (USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET)
			;                            /* 等待发送完成 */
		USART_SendData(USARTx, *pStr++); /* 发送数据 */
	}
}


//只需要写DMA部分  DMA2 数据流7  通道4
void MyUart1DMA_SendConfig(void)
{

}


//开启一次DMA传输
//DMA_Streamx:DMA数据流,DMA1_Stream0~7/DMA2_Stream0~7
//ndtr:数据传输量
void MYDMA_Enable(DMA_Stream_TypeDef *DMA_Streamx,u16 ndtr)
{

    DMA_Cmd(DMA_Streamx, DISABLE);                      //关闭DMA传输

    while (DMA_GetCmdStatus(DMA_Streamx) != DISABLE){}    //确保DMA可以被设置

    DMA_SetCurrDataCounter(DMA_Streamx,ndtr);          //数据传输量

    DMA_Cmd(DMA_Streamx, ENABLE);                      //开启DMA传输

    while( DMA_GetFlagStatus(DMA_Streamx, DMA_FLAG_TCIF7) == RESET); //等待发送完成
    DMA_ClearFlag(DMA_Streamx, DMA_FLAG_TCIF7);

}

//接收数据 DMA2  数据流5  通道4
void MyUart1DMA_RecvConfig(void)
{
	DMA_InitTypeDef  DMA_InitStruct;
	NVIC_InitTypeDef  NVIC_InitStruct;

	//使能时钟
	//RCC_AHB1PeriphResetCmd(RCC_AHB1Periph_DMA2, ENABLE); //!!!!官方注释有问题

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);

	//2.先恢复默认设置
	DMA_DeInit(DMA2_Stream5);
	while(DMA_GetCmdStatus(DMA2_Stream5) != DISABLE){}//等待DMA可配置

	//3.DMA初始化
	DMA_InitStruct.DMA_Channel=DMA_Channel_4; //通道4
	DMA_InitStruct.DMA_PeripheralBaseAddr= (uint32_t)&(USART1->DR); //串口1的数据地址
	DMA_InitStruct.DMA_Memory0BaseAddr=(uint32_t)Recvbuf; //内存的地址 接收数据
	DMA_InitStruct.DMA_DIR=DMA_DIR_PeripheralToMemory; //传输方向：外设到内存
	DMA_InitStruct.DMA_BufferSize=6; //大小 可以修改宏定义
	DMA_InitStruct.DMA_PeripheralInc=DMA_PeripheralInc_Disable; //外设地址 不递增
	DMA_InitStruct.DMA_MemoryInc=DMA_MemoryInc_Enable; //内存数组 递增
	DMA_InitStruct.DMA_PeripheralDataSize=DMA_PeripheralDataSize_Byte; //单字节
	DMA_InitStruct.DMA_MemoryDataSize=DMA_MemoryDataSize_Byte; //单字节
	DMA_InitStruct.DMA_Mode=DMA_Mode_Circular;//DMA_Mode_Normal; //模式 普通模式 /循环模式
	DMA_InitStruct.DMA_Priority=DMA_Priority_VeryHigh; //最高优先级
	DMA_InitStruct.DMA_FIFOMode=DMA_FIFOMode_Disable; //不用FIFO
	DMA_InitStruct.DMA_FIFOThreshold=DMA_FIFOThreshold_Full;
	DMA_InitStruct.DMA_MemoryBurst=DMA_MemoryBurst_Single; //单个
	DMA_InitStruct.DMA_PeripheralBurst=DMA_PeripheralBurst_Single;

	DMA_Init(DMA2_Stream5, &DMA_InitStruct);

	//5.NVIC
	NVIC_InitStruct.NVIC_IRQChannel=DMA2_Stream5_IRQn;//DMA中断通道
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;

	NVIC_Init(&NVIC_InitStruct);

	DMA_ITConfig(DMA2_Stream5, DMA_IT_TC,ENABLE);

	DMA_Cmd(DMA2_Stream5, ENABLE);

}

void DMA2_Stream5_IRQHandler(void)
{
	if(DMA_GetITStatus(DMA2_Stream5, DMA_IT_TCIF5)==SET)
	{
		Recvflag=1;
	}
	DMA_ClearITPendingBit(DMA2_Stream5, DMA_IT_TCIF5);
}