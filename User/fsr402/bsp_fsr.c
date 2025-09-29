#include "bsp_fsr.h"

void FSR402_Init(void){
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHBPeriphClockCmd(FSR402_AO_GPIO_CLK, ENABLE);
	
	//1、配置GPIO为模拟输入
	GPIO_InitStructure.GPIO_Pin = FSR402_AO_GPIO_PIN;															
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(FSR402_AO_GPIO_PORT, &GPIO_InitStructure);
	
	ADCx_Init();
}

#if MODE
uint16_t FSR402_ADC_Read(void)
{
	//设置指定ADC的规则组通道，采样时间
	return ADC_GetValue();
}
#endif

uint16_t FSR402_GetData(void)
{
	
	#if MODE
	uint32_t  tempData = 0;
	for (uint8_t i = 0; i < FSR402_READ_TIMES; i++)
	{
		tempData += FSR402_ADC_Read();
		SysTick_Delay_ms(5);
	}

	tempData /= FSR402_READ_TIMES;
	return 4095 - (uint16_t)tempData;
	
	#else
	uint16_t tempData;
	tempData = !GPIO_ReadInputDataBit(FSR402_DO_GPIO_PORT, FSR402_DO_GPIO_PIN);
	return tempData;
	#endif
}

//功能：将一个范围内的值线性映射到另一个范围
u16 map(u16 x, u16 in_min, u16 in_max, u16 out_min, u16 out_max) {
 return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
