#include "Serial.h"

static FlagStatus Serial_Flag = RESET;      /* 接收到数据标志位 */
static uint8_t Serial_Buf[SERIAL_BUF_SIZE]; /* 接收到的数据数组 */

//==========================================================
//	函数名称：	Serial_Init
//	函数功能：	打印串口初始化
//	入口参数：	buf:存储获取数据的指针地址
//	返回参数：	无
//	说明：
//==========================================================
void Serial_Init(uint8_t **buf)
{
    SERIAL_USART_INIT(115200);
    *buf = Serial_Buf;
}

//==========================================================
//	函数名称：	Serial_Rec_Flag
//	函数功能：	Serial接收到数据标志位
//	入口参数：	无
//	返回参数：	SET:接收完成    RESET:未完成接收
//	说明：
//==========================================================
FlagStatus Serial_Rec_Flag(void)
{
    if (Serial_Flag == SET)
    {
        Serial_Flag = RESET;
        return SET;
    }
    return RESET;
}

//==========================================================
//	函数名称：	USART1_IRQHandler_Callback
//	函数功能：	串口1中断回调函数
//	入口参数：	data：获取数据  idle:空闲，接收完成
//	返回参数：	无
//	说明：
//==========================================================
void USART1_IRQHandler_Callback(uint8_t data, FlagStatus idle)
{
    static uint8_t RxState = 0;       /* 状态变量 */
    static uint8_t RxData_length = 0; /* 接收数据数量 */

    if (idle == SET)
    {
        RxState = 0;                      /* 状态置0 */
        Serial_Buf[RxData_length] = '\0'; /* 结尾 */
        Serial_Flag = SET;                /* 接收完成 */
    }
    else if (RxState == 0) /* 未接收 */
    {
        RxState = 1;          /* 状态置1 */
        RxData_length = 0;    /* 接收数据数量清零 */
        Serial_Buf[0] = data; /* 获取接收数据 */
        RxData_length++;      /* 接收数据数量加1 */
    }
    else if (RxState == 1) /* 接收中 */
    {
        Serial_Buf[RxData_length] = data;          /* 获取接收数据 */
        if (RxData_length < (SERIAL_BUF_SIZE - 1)) /* 限制RxData_length长度,尾部空一位置用于'\0' */
            RxData_length++;                       /* 接收数据数量加1 */
    }
}

