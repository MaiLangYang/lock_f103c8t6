//#include "delay.h"
#include "bsp_systick.h"
//#include "usart.h"
#include "adc.h"
#include "math.h"
#include "./dwt_delay/core_delay.h" 

//初始化ADC
//这里我们仅以规则通道为例
//我们默认将开启通道0~3	
void pressure_sensor_init(void)  //ADC通道初始化
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	ADC_InitTypeDef ADC_InitStructure; 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_ADC1	, ENABLE );	  //使能GPIOB,ADC1通道时钟
  
	/*PB0设置为模拟输入*/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				 // 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN; 		 //模拟输入
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //分频因子6时钟为72M/6=12MHz

 	ADC_DeInit(ADC1);  //将外设 ADC1 的全部寄存器重设为缺省值
 
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器

	ADC_TempSensorVrefintCmd(ENABLE); //开启内部温度传感器
	
 
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1

	ADC_ResetCalibration(ADC1);	//重置指定的ADC1的复位寄存器

	while(ADC_GetResetCalibrationStatus(ADC1));	//获取ADC1重置校准寄存器的状态,设置状态则等待

	ADC_StartCalibration(ADC1);	 //

	while(ADC_GetCalibrationStatus(ADC1));		//获取指定ADC1的校准程序,设置状态则等待
}

u16 T_Get_Adc()   
{
 
	ADC_RegularChannelConfig(ADC1, ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道3,第一个转换,采样时间为239.5周期(换成55.5周期没有区别) 			    
 
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束
	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}

//得到ADC采样内部温度传感器的值
//取10次,然后平均
//u16 T_Get_Temp(void)
//	{
//	u16 temp_val=0;
//	u8 t;
//	for(t=0;t<10;t++)
//		{
//		temp_val+=T_Get_Adc(ADC_Channel_16);	  //TampSensor
//		Delay_ms(5);
//		}
//	return temp_val/10;
//	}

 //获取通道ch的转换值
//取times次,然后平均
u16 T_Get_Adc_Average(void)
{
	u32 temp_val=0;
	u8 t;
	for(t=0; t < FSR402_READ_TIMES; t++)
	{
		temp_val+=T_Get_Adc();
		Delay_ms(5);
	}
	return 4095 - temp_val/FSR402_READ_TIMES;
} 	   

//功能：将一个范围内的值线性映射到另一个范围
long map(long x, long in_min, long in_max, long out_min, long out_max) {
 return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}


