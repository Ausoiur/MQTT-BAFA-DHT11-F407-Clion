#include "sys.h"
//////////////////////////////////////////////////////////////////////////////////

//系统时钟初始化
//包括时钟设置/中断管理/GPIO设置等
//STM32F4工程模板-库函数版本
//genbotter.com
//********************************************************************************
//修改说明
//无
//////////////////////////////////////////////////////////////////////////////////


//THUMB指令不支持汇编内联
//采用如下方法实现执行汇编指令WFI
void WFI_SET(void)
{
    __asm volatile("wfi");
}
//关闭所有中断(但是不包括fault和NMI中断)
void INTX_DISABLE(void)
{
    __asm volatile("cpsid i");
    __asm volatile("bx lr");
}
//开启所有中断
void INTX_ENABLE(void)
{
    __asm volatile("cpsie i");
    __asm volatile("bx lr");
}
//设置栈顶地址
//addr:栈顶地址
void MSR_MSP(u32 addr)
{
    __asm volatile("msr msp, r0"); 			//set Main Stack value
    __asm volatile("bx r14");
}
