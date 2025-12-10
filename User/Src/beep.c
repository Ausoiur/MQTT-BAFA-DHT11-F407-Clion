#include "beep.h"
volatile uint32_t beep_h = 0;
volatile uint32_t beep_l = 0;

//PF8
void Beep_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	//1.
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF,ENABLE);
	
	
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_100MHz;
	GPIO_InitStruct.GPIO_OType=GPIO_OType_PP;
	GPIO_InitStruct.GPIO_PuPd=GPIO_PuPd_NOPULL;
	
	GPIO_Init(GPIOF,&GPIO_InitStruct);

	GPIO_ResetBits(GPIOF, GPIO_Pin_8);
}

void set_beep(uint16_t f)
{
	if(f==0){ //???f=0?????????
		
//		TIM_SetAutoreload(TIM6,1);
//		TIM_SetAutoreload(TIM6,0);
//		TIM_SetCompare1(TIM1,0);
		beep_h = 0;
		beep_l = 0;
	}else{ //???????????????
//		TIM_SetAutoreload(TIM6,(1000000/f));
//		TIM_SetAutoreload(TIM6,(1000000/f)/15);
		beep_h = (1000000/f);
		beep_l = (1000000/f)/15 + 1;
	}
}
