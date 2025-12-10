#include "adc.h"
#include "usart.h"
#include "IO_Retarget.h"
//PA5  ADC1--IN4
void STM32_ADCConfig(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	ADC_InitTypeDef  ADC_InitStruct;
	ADC_CommonInitTypeDef  ADC_CommonInitStruct;
	//使能时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	//引脚初始化
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AN;
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStruct);

	//GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, uint8_t GPIO_AF);
	//ADC参数初始化
	ADC_InitStruct.ADC_Resolution=ADC_Resolution_12b;//12位精度
	ADC_InitStruct.ADC_ScanConvMode=DISABLE;//单个  不需要扫描
	ADC_InitStruct.ADC_ContinuousConvMode=ENABLE; //连续转换
	ADC_InitStruct.ADC_ExternalTrigConvEdge=ADC_ExternalTrigConvEdge_None; //不用外部触发 则使用软件触发
	//ADC_InitStruct.ADC_ExternalTrigConv=
	ADC_InitStruct.ADC_DataAlign=ADC_DataAlign_Right; //右对齐
	ADC_InitStruct.ADC_NbrOfConversion=1;

	ADC_Init(ADC1, &ADC_InitStruct);

	//ADC分频及采样间隔初始化
	ADC_CommonInitStruct.ADC_Mode=ADC_Mode_Independent; //独立模式
	ADC_CommonInitStruct.ADC_Prescaler=ADC_Prescaler_Div4; //预分频《36MHz
	ADC_CommonInitStruct.ADC_DMAAccessMode=ADC_DMAAccessMode_Disabled;
	ADC_CommonInitStruct.ADC_TwoSamplingDelay=ADC_TwoSamplingDelay_5Cycles; //采样间隔

	ADC_CommonInit(&ADC_CommonInitStruct);

	//ADC使能
	ADC_Cmd(ADC1, ENABLE);

	//规则通道
	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 1, ADC_SampleTime_3Cycles);
}


//软件转换
uint16_t STM32_ADCGetValue(void)
{
    uint16_t value;
     //先软件开启转换
    ADC_SoftwareStartConv(ADC1);

    //等待转换结束
    while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC) == RESET);

    value = ADC_GetConversionValue(ADC1);
    return value;
}



__IO uint16_t uhADCxConvertedValue = 0;
__IO uint32_t uwADCxConvertedVoltage = 0;



//PF7  ADC3-IN5
void LDR_Config(void)
{
	ADC_InitTypeDef       ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	DMA_InitTypeDef       DMA_InitStructure;
	GPIO_InitTypeDef      GPIO_InitStructure;

	/* Enable ADCx, DMA and GPIO clocks ****************************************/
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3, ENABLE);


	/* DMA2 Stream0 channel2 configuration **************************************/
	DMA_InitStructure.DMA_Channel = DMA_Channel_2;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC3->DR;
	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)&uhADCxConvertedValue;
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
	DMA_InitStructure.DMA_BufferSize = 1;
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Disable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
	DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;

	DMA_Init(DMA2_Stream0, &DMA_InitStructure);

	DMA_Cmd(DMA2_Stream0, ENABLE);

	/* Configure ADC3 Channel7 pin as analog input ******************************/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL ;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* ADC Common Init **********************************************************/
	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;
	ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
	ADC_CommonInit(&ADC_CommonInitStructure);

	/* ADC3 Init ****************************************************************/
	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T1_CC1;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfConversion = 1;
	ADC_Init(ADC3, &ADC_InitStructure);

	/* ADC3 regular channel7 configuration **************************************/
	ADC_RegularChannelConfig(ADC3, ADC_Channel_5, 1, ADC_SampleTime_3Cycles);

	/* Enable DMA request after last transfer (Single-ADC mode) */
	ADC_DMARequestAfterLastTransferCmd(ADC3, ENABLE);

	/* Enable ADC3 DMA */
	ADC_DMACmd(ADC3, ENABLE);

	/* Enable ADC3 */
	ADC_Cmd(ADC3, ENABLE);
}

void MyLDR_GetValue(void)
{
	RetargetInit(USART1);
    ADC_SoftwareStartConv(ADC3);

    //等待转换结束
    while(ADC_GetFlagStatus(ADC3,ADC_FLAG_EOC) == RESET);
		uwADCxConvertedVoltage = uhADCxConvertedValue *3300/0xFFF;
		//printf("uhADCxConvertedValue=%d\r\n",uhADCxConvertedValue); //转换为电压  需要进行换算
		printf("uwADCxConvertedVoltage=%d\r\n",uwADCxConvertedVoltage); //转换为电压  需要进行换算
		//uhADCxConvertedValue=0;
		DMA_Cmd(DMA2_Stream0, DISABLE);
		DMA_SetCurrDataCounter(DMA2_Stream0, 1);
		DMA_Cmd(DMA2_Stream0, ENABLE);
}

