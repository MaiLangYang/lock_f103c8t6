#ifndef __BSP_FSR_H
#define __BSP_FSR_H
#include "stm32f10x.h"
#include "bsp_adc.h"
#include "bsp_systick.h"

//模式选择	
//模拟AO:	1			数字DO:	0
#define	MODE 	1

#define FSR402_READ_TIMES	10  //薄膜压力传感器ADC循环读取次数

//最小量程 型号：FSR402,单位是g，最小量程是0g
#define PRESS_MIN	0
//最大量程 型号：FSR402,单位是g，最大量程是1kg
#define PRESS_MAX	1000

//定义有效的数字电压范围
#define VOLTAGE_MIN	100
#define VOLTAGE_MAX	3300

// FSR402 GPIO宏定义
#if MODE
#define		FSR402_AO_GPIO_CLK								RCC_APB2Periph_GPIOC
#define 	FSR402_AO_GPIO_PORT								GPIOC
#define 	FSR402_AO_GPIO_PIN								GPIO_Pin_0
//#define   ADC_CHANNEL               				ADC_Channel_0	// ADC 通道宏定义

#else
#define		FSR402_DO_GPIO_CLK								RCC_APB2Periph_GPIOA
#define 	FSR402_DO_GPIO_PORT								GPIOA
#define 	FSR402_DO_GPIO_PIN								GPIO_Pin_1			

#endif

void FSR402_Init(void);
uint16_t FSR402_GetData(void);
u16 map(u16 x, u16 in_min, u16 in_max, u16 out_min, u16 out_max);
#endif
