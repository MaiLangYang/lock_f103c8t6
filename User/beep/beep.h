#ifndef __BEEP_H
#define __BEEP_H
#include "bsp_systick.h"

// 蜂鸣器 GPIO宏定义
#define		BEEP_GPIO_CLK								RCC_APB2Periph_GPIOA
#define 	BEEP_GPIO_PORT							GPIOA
#define 	BEEP_GPIO_PIN								GPIO_Pin_8

//使用标准固件库
#define BEEP(a) if(a==1)	GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN);\
								 else	GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN);
	
//#define BEEP	PAout(8)	
void beep_init(void);

#endif
