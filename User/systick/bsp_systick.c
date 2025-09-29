#include "bsp_systick.h"

void SysTick_Init(void){
	/*
	SystemCoreClock / 1000		  1ms中断一次
	SystemCoreClock / 100000		10us中断一次
	SystemCoreClock / 1000000		1us中断一次
	*/
	if(SysTick_Config(SystemCoreClock/1000) == 1)
	{
		while(1);
	}
	
	// 关闭滴答定时器  
	//SysTick->CTRL &= ~ SysTick_CTRL_ENABLE_Msk;
	
  // 使能滴答定时器  1ms中断一次
	SysTick->CTRL |=  SysTick_CTRL_ENABLE_Msk;
}

#if 0
//查询方式实现延时
void SysTick_Delay_us(uint32_t us){
	uint32_t i;
	SysTick_Config(72);
	for(i=0; i<us; i++){
		while(! (SysTick->CTRL & (1<<16)) );
	}
	//关闭Systick定时器
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
	SysTick->VAL = 0X00; //清空计数器
}

void SysTick_Delay_ms(uint32_t ms){
	uint32_t i;
	SysTick_Config(72000);
	for(i=0; i<ms; i++){
		while(! (SysTick->CTRL & (1<<16)) ){
		}
	}
	//关闭Systick定时器
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
	SysTick->VAL = 0X00; //清空计数器
}

#endif
