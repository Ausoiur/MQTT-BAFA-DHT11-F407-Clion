#include "ESP01S.h"

static char ESP01S_MQTT_UID[] = "3f65d04395db4fbdae4b64b904dd5f8b"; /* 连接巴法云的秘钥 */
char ESP01S_MQTT_TOPIC_LED[] = "led002";                            /* 连接巴法云的主题LED */
char ESP01S_MQTT_TOPIC_HUMI[] = "humi004";                          /* 连接巴法云的主题湿度 */
char ESP01S_MQTT_TOPIC_TEMP[] = "temp004";                          /* 连接巴法云的主题温度 */

static char ESP01S_WIFI_SSID[] = "MEIZU20Pro";      /* 连接wifi的名称 */
static char ESP01S_WIFI_PASSWORD[] = "88888888"; /* 连接wifi的密码 */

static uint8_t ESP01S_buf[ESP01S_BUF_SIZE];    /* 接收ESP-01s的返回数据数组 */
static FlagStatus ESP01S_buf_continue = RESET; /* 是否允许接收多组数据 */
static FlagStatus Recive_end_Flag = RESET;     /* ESP01S数据接收完成标志位 */
static FlagStatus Recive_Busy = RESET;         /* ESP01S数据接收中标志位 */
static FlagStatus MQTT_On_Line_Flag = RESET;   /* MQTT在线标志位 */
static FlagStatus MQTT_Ping_Flag = RESET;      /* MQTT发送心跳标志位 */
static uint8_t MQTT_Ping_Time_s = 0;           /* MQTT心跳时间（s） */
static uint16_t RxData_length = 0;             /* 接收数据长度 */

//==========================================================
//	函数名称：	ESP01S_Recive_Clean
//	函数功能：	接收信息清除
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
static void ESP01S_Recive_Clean(void)
{
    RxData_length = 0;       /* 接收数据数量清零 */
    ESP01S_buf[0] = '\0';    /* 清除接收数据 */
    Recive_Busy = RESET;     /* 清除数据接收中标志位 */
    Recive_end_Flag = RESET; /* 清除ESP01S接收数据标志位 */
}

//==========================================================
//	函数名称：	ESP01S_SendCmd_Printf
//	函数功能：	发送命令
//	入口参数：	cmd：命令
//			   fmt：输入信息
//	返回参数：	SET-成功	RESET-失败
//	说明：
//==========================================================
static FlagStatus ESP01S_SendCmd_Printf(char *res, char *fmt, ...)
{
    char String[ESP01S_BUF_SIZE]; /* 接收输入变量数组，如果数组不够大，可以修改一下 */
    uint16_t times = 50;           /* 检查返回数据次数 */
    va_list arg;
    va_start(arg, fmt);
    vsprintf(String, fmt, arg);

    ESP01S_buf_continue = SET; /* 允许接收多组数据 */
    do
    {
        while (Recive_Busy == SET) /* 等待串口空闲 */
        {
            delay_ms(1);
        }
        ESP01S_Recive_Clean(); /* 接收信息清零 */
        ESP01S_Printf(String); /* 发送命令 */
        delay_ms(5);
    } while ((strstr((const char *)ESP01S_buf, "busy s...") != NULL) || (strstr((const char *)ESP01S_buf, "busy p...") != NULL)); /* 输入正常 */

    while (times--)
    {
        while (Recive_Busy == SET) /* 等待接收完成 */
        {
            delay_ms(1);
        }
        if (strstr((const char *)ESP01S_buf, res) != NULL) /* 如果检索到关键词 */
        {
            ESP01S_buf_continue = RESET; /* 禁止接收多组数据 */
            Recive_end_Flag = RESET;     /* 清除ESP01S接收数据标志位 */
            return SET;
        }
        delay_ms(10);
    }

    Recive_end_Flag = RESET;     /* 清除ESP01S接收数据标志位 */
    ESP01S_buf_continue = RESET; /* 禁止接收多组数据 */
    return RESET;
}

//==========================================================
//	函数名称：	ESP01S_EXIT_CIPMODE
//	函数功能：	ESP01S退出穿透模式
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
static void ESP01S_EXIT_CIPMODE(void)
{
    if (ESP01S_SendCmd_Printf("OK", "AT\r\n") == SET)
        return;

    Serial_Printf("退出透传模式\r\n");
    delay_ms(40);
    while (Recive_Busy == SET)
        ;                 /* 等待串口空闲 */
    ESP01S_Printf("+++"); /* 退出透传发送 */
    delay_ms(40);
    ESP01S_SendCmd_Printf("OK", "AT+CIPMODE=0\r\n"); /* 退出透传模式 */
    ESP01S_SendCmd_Printf("OK", "AT+CIPCLOSE\r\n");  /* 断开连接 */
}

//==========================================================
//	函数名称：	ESP01S_Status
//	函数功能：	ESP01S状态
//	入口参数：	无
//	返回参数：	状态
//	说明:   0: ESP station 为未初始化状态
//          1: ESP station 为已初始化状态，但还未开始 Wi-Fi 连接
//          2: ESP station 已连接 AP，获得 IP 地址
//          3: ESP station 已建立 TCP、UDP 或 SSL 传输
//          4: ESP 设备所有的 TCP、UDP 和 SSL 均断开
//          5: ESP station 开始过 Wi-Fi 连接，但尚未连接上 AP 或从 AP 断开
//==========================================================
static uint8_t ESP01S_Status(void)
{
    uint8_t status = 0;
    ESP01S_EXIT_CIPMODE(); /* 退出透传模式 */

    if (ESP01S_SendCmd_Printf("OK", "AT+CIPSTATUS\r\n") == SET) /* 查询连接状态和信息 */
    {
        status = atoi(strstr((char *)ESP01S_buf, "STATUS:") + strlen("STATUS:")); /* 获取STATUS:后一位数字 */
        Serial_Printf("ESP01S连接模式为：%d\r\n", status);                        /* 串口打印 */
    }
    return status;
}

//==========================================================
//	函数名称：	MQTT_SendCmd
//	函数功能：	MQTT发送命令
//	入口参数：	cmd：命令
//             topic：主题
//	返回参数：	无
//	说明：
//==========================================================
static void MQTT_SendCmd(_MQTT_Cmd cmd, char *topic)
{
    ESP01S_SendCmd_Printf("cmd", "cmd=%d&uid=%s&topic=%s\r\n", cmd, ESP01S_MQTT_UID, topic);
}

//==========================================================
//	函数名称：	WIFI_Connect
//	函数功能：	WIFI设置
//	入口参数：	ssid:WIFI名称
//	           pwd:WIFI密码
//	返回参数：	是否连接成功
//	说明：
//==========================================================
static FlagStatus WIFI_Connect(char *ssid, char *pwd)
{
    Serial_Printf("\r\nWIFI连接\r\n");                                                      /* 串口打印 */
    if (ESP01S_SendCmd_Printf("OK", "AT+CWMODE=1\r\n") == SET)                              /* 1 station模式 2 AP路由器模式 3 station+AP混合模式 */
        return ESP01S_SendCmd_Printf("CONNECTED", "AT+CWJAP=\"%s\",\"%s\"\r\n", ssid, pwd); /* 连接WIFI */
    return RESET;
}

//==========================================================
//	函数名称：	MQTT_Connect
//	函数功能：	连接MQTT
//	入口参数：	是否连接成功
//	返回参数：	无
//	说明：
//==========================================================
static FlagStatus MQTT_Connect(void)
{
    Serial_Printf("MQTT连接\r\n");                              /* 串口打印 */

    // /* * ！！！关键修改！！！
    //  * 必须先设置 ESP-01S 为单连接模式 (CIPMUX=0)，
    //  * 才能成功设置透传模式 (CIPMODE=1)。
    //  */
    // if (ESP01S_SendCmd_Printf("OK", "AT+CIPMUX=0\r\n") == RESET)
    // {
    //     Serial_Printf("设置单连接模式(CIPMUX=0)失败\r\n");
    //     // 尝试复位模块，让下次循环重试
    //     ESP01S_SendCmd_Printf("OK", "AT+RST\r\n");
    //     delay_ms(2000); // 等待复位
    //     return RESET;
    // }
    //
    // delay_ms(100); // 稍微等待一下
    //
    // /* * 现在再设置透传模式，因为 CIPMUX=0 已经设置成功，
    //  * 这条指令现在应该会成功。
    //  */

    if (ESP01S_SendCmd_Printf("OK", "AT+CIPMODE=1\r\n") == SET) /* 设置为透传模式 */
    {
        if (ESP01S_SendCmd_Printf("OK", ESP01S_MQTT_INFO) == SET) /* 连接到MQTT服务器 */
        {
            if ((ESP01S_SendCmd_Printf(">", "AT+CIPSEND\r\n")) == SET) /* 进入透传模式，下面发的都会无条件传输 */
            {
                delay_ms(200);
                MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_LED);                       /* 订阅主题 */
                MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_HUMI);                      /* 订阅主题 */
                MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_TEMP);                      /* 订阅主题 */
                MQTT_On_Line_Flag = ESP01S_SendCmd_Printf(MQTT_PING_REC, MQTT_PING_CMD); /* 发送MATT心跳，判断是否连接 */

                if (MQTT_On_Line_Flag == SET)
                    Serial_Printf("MQTT订阅成功\r\n"); /* 串口打印 */

                return MQTT_On_Line_Flag;
            }
        }
    }
    return RESET;
}

//==========================================================
//	函数名称：	ESP01S_Init
//	函数功能：	初始化ESP01S
//	入口参数：	buf:存储获取数据的指针地址
//	返回参数：	无
//	说明：
//==========================================================
void ESP01S_Init(uint8_t **buf)
{
    uint8_t status; /* ESP01S连接状态 */

    ESP01S_USART_INIT(115200);             /* ESP01S连接串口初始化 */
    *buf = ESP01S_buf;                     /* 传递参数 */
    Serial_Printf("\r\nESP01S初始化\r\n"); /* 串口打印 */
    delay_ms(10);
    MQTT_On_Line_Flag = ESP01S_SendCmd_Printf(MQTT_PING_REC, MQTT_PING_CMD); /* 心跳连接，cpu重启，ESP01S保持上电 */
    if (MQTT_On_Line_Flag == SET)
    {
        MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_LED);  /* 订阅主题 */
        MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_HUMI); /* 订阅主题 */
        MQTT_SendCmd(MQTT_Cmd_Add, ESP01S_MQTT_TOPIC_TEMP); /* 订阅主题 */
        Serial_Printf("\r\nMQTT在线\r\n");                  /* 串口打印 */
        return;
    }

    status = ESP01S_Status();       /* 获取ESP01S连接状态 */
    if (status == 0|| status == 1 || status == 5) /* 未连接或连接后断开 */
    {
        WIFI_Connect(ESP01S_WIFI_SSID, ESP01S_WIFI_PASSWORD); /* 连接FIWI */
        MQTT_Connect();                                       /* 连接MQTT */
    }
    else
        MQTT_Connect(); /* 连接MQTT */
}

//==========================================================
//	函数名称：	ESP01S_On_Line_Feedback
//	函数功能：	ESP01S在线反馈
//	入口参数：	无
//	返回参数：	无
//	说明：100ms执行一次
//==========================================================
void ESP01S_On_Line_Feedback(void)
{
    MQTT_Ping_Time_s = 0;    /* 心跳时间清理 */
    MQTT_On_Line_Flag = SET; /* MQTT在线 */
}

//==========================================================
//	函数名称：	ESP01S_ALL
//	函数功能：	ESP01S循环执行部分
//	入口参数：	无
//	返回参数：	无
//	说明：
//==========================================================
void ESP01S_ALL(void)
{
    uint8_t status; /* ESP01S连接状态 */

    if (MQTT_Ping_Flag == SET) /* MQTT发送心跳标志位 */
    {
        MQTT_On_Line_Flag = ESP01S_SendCmd_Printf(MQTT_PING_REC, MQTT_PING_CMD); /* 发送MATT心跳，判断是否连接 */
        if (MQTT_On_Line_Flag == RESET)
        {
            Serial_Printf("MQTT离线\r\n"); /* 串口打印 */
        }
        MQTT_Ping_Flag = RESET; /* 清除标志位 */
    }

    if (MQTT_On_Line_Flag == RESET) /* MQTT不在线 */
    {
        status = ESP01S_Status();                      /* 获取ESP01S连接状态 */
        if (status == 0 || status == 1 || status == 5) /* 未连接或连接后断开 */
        {
            WIFI_Connect(ESP01S_WIFI_SSID, ESP01S_WIFI_PASSWORD); /* 连接FIWI */
            MQTT_Connect();                                       /* 连接MQTT */
        }
        else
            MQTT_Connect(); /* 连接MQTT */
    }
}

//==========================================================
//	函数名称：	ESP01S_Loop_1s
//	函数功能：	ESP01S定时执行部分
//	入口参数：	无
//	返回参数：	无
//	说明：1s执行一次
//==========================================================
void ESP01S_Loop_1s(void)
{
    MQTT_Ping_Time_s++;

    if (MQTT_Ping_Time_s >= MQTT_PING_TIME_MAX) /* 心跳 */
    {
        MQTT_Ping_Flag = SET; /* MQTT心跳 */
        MQTT_Ping_Time_s = 0;
    }
}

//==========================================================
//	函数名称：	USART2_IRQHandler_Callback
//	函数功能：	串口2中断回调函数
//	入口参数：	data：获取数据  idle:空闲，接收完成
//	返回参数：	无
//	说明：
//==========================================================
void USART3_IRQHandler_Callback(uint8_t data, FlagStatus idle)
{
    Recive_Busy = SET;          /* 数据接收中标志位 */
    static uint8_t RxState = 0; /* 接收状态 */

    if (idle == SET) /* 接收完成 */
    {
        RxState = 0;                          /* 状态置0 */
        Recive_end_Flag = SET;                /* 接收完成 */
        Recive_Busy = RESET;                  /* 清除数据接收中标志位 */
        // if (ESP01S_buf_continue == RESET)     /* 禁止接收多组数据状态下，接收完成后加'\0'结尾 */
            ESP01S_buf[RxData_length] = '\0'; /* 结尾 */
    }
    else if (RxState == 0) /* 未接收 */
    {
        Recive_end_Flag = RESET; /* 未接收 */
        RxState = 1;             /* 状态置1 */

        if (ESP01S_buf_continue == RESET)          /* 禁止接收多组数据状态下，接收第一个data时，RxData_length置0 */
            RxData_length = 0;                     /* 接收数据数量清零 */
        ESP01S_buf[RxData_length] = data;          /* 获取接收数据 */
        if (RxData_length < (ESP01S_BUF_SIZE - 2)) /* 限制RxData_length长度，尾部空一位置用于'\0' */
            RxData_length++;                       /* 接收数据数量加1 */
    }
    else if (RxState == 1) /* 接收中 */
    {
        ESP01S_buf[RxData_length] = data;          /* 获取接收数据 */
        if (RxData_length < (ESP01S_BUF_SIZE - 2)) /* 限制RxData_length长度，尾部空一位置用于'\0' */
            RxData_length++;                       /* 接收数据数量加1 */
    }
}

//==========================================================
//	函数名称：	ESP01S_Rec_Flag
//	函数功能：	ESP01S接收到数据标志位
//	入口参数：	无
//	返回参数：	SET:接收完成    RESET:未完成接收
//	说明：
//==========================================================
FlagStatus ESP01S_Rec_Flag(void)
{
    if (Recive_end_Flag == SET) /* 接收完成 */
    {
        Recive_end_Flag = RESET; /* 清除ESP01S接收数据标志位 */
        return SET;
    }

    return RESET;
}

//==========================================================
//	函数名称：	MQTT_Set_LED
//	函数功能：	LED控制
//	入口参数：	state：开关
//             num：亮度
//	返回参数：	无
//	说明：
//==========================================================
void MQTT_Set_LED(FunctionalState state, uint8_t num)
{
    if (state == DISABLE)
        ESP01S_SendCmd_Printf("cmd=2", "cmd=2&uid=%s&topic=%s&msg=off\r\n", ESP01S_MQTT_UID, ESP01S_MQTT_TOPIC_LED);
    else
        ESP01S_SendCmd_Printf("cmd=2", "cmd=2&uid=%s&topic=%s&msg=on#%d\r\n", ESP01S_MQTT_UID, ESP01S_MQTT_TOPIC_LED, num);
}

//==========================================================
//	函数名称：	MQTT_Send_humi_temp
//	函数功能：	发送温湿度
//	入口参数：	humi：       湿度整数位
//             humi_dec：   湿度小数位
//	           temp：       温度整数位
//             temp_dec：   温度小数位
//	返回参数：	无
//	说明：
//==========================================================
void MQTT_Send_humi_temp(uint8_t humi, uint8_t humi_dec, uint8_t temp, uint8_t temp_dec)
{
    ESP01S_SendCmd_Printf("cmd=2", "cmd=2&uid=%s&topic=%s&msg=%d.%d\r\n", ESP01S_MQTT_UID, ESP01S_MQTT_TOPIC_HUMI, humi, humi_dec); /* 发送湿度 */
    ESP01S_SendCmd_Printf("cmd=2", "cmd=2&uid=%s&topic=%s&msg=%d.%d\r\n", ESP01S_MQTT_UID, ESP01S_MQTT_TOPIC_TEMP, temp, temp_dec); /* 发送温度 */
}

//==========================================================
//	函数名称：	ESP01S_Send_String
//	函数功能：	发送数据到ESP01S
//	入口参数：	string:输入数据
//	返回参数：	无
//	说明：     发送"to_esp01s:on"后，后面发送的信息直接转发给ESP01S，
//            全部发送结束后，发送"to_esp01s:off"，后面发送的信息不再转发
//            可用于测试，手动初始化等
//==========================================================
void ESP01S_Send_String(uint8_t *string)
{
    static FunctionalState start = DISABLE;
    if (start == DISABLE)
    {
        if (strstr((const char *)string, "to_esp01s:on") != NULL) /* 开启 */
        {
            start = ENABLE;
            Serial_Printf("开启串口转发到ESP01S\r\n");
        }
    }
    else
    {
        while (Recive_Busy == SET)
            ;                                                      /* 等待串口空闲 */
        if (strstr((const char *)string, "to_esp01s:off") != NULL) /* 关闭 */
        {
            start = DISABLE;
            Serial_Printf("关闭串口转发到ESP01S\r\n");
        }
        else if (strstr((const char *)string, "+++") != NULL) /* 退出透传 */
            ESP01S_Printf("%s", string);                      /* 串口接收数据发送给ESP01S */
        else
            ESP01S_Printf("%s\r\n", string); /* 串口接收数据发送给ESP01S */
    }
}

