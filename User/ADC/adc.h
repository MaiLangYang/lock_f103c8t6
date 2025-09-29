#ifndef __TSENSOR_H
#define __TSENSOR_H	
#include "stm32f10x.h"

//最小量程 根据具体型号对应手册获取,单位是g，这里以RP-18.3-ST型号为例，最小量程是20g
#define PRESS_MIN	20
//最大量程 根据具体型号对应手册获取,单位是g，这里以RP-18.3-ST型号为例，最大量程是6kg
#define PRESS_MAX	6000
#define PRESS_THRESHOLD 1500
// 2. AO引脚输出的电压有效范围是0.1v到3.3v，而实际根据不同传感器范围会在这个范围内，并不一定是最大值3.3v，也可能低于3.3v，要实际万用表测量，
// 	例程只是给出理论值，想要精确请自行万用表测量然后修正以下2个AO引脚电压输出的最大和最小值
//调节方法：
//薄膜压力传感器的AO引脚输出的增益范围是通过板载AO_RES电位器调节实现的，
//想要稍微精准点，需要自己给定具体已知力，然后调节AO_RES电位器到串口输出重量正好是自己给定力就可以了
#define VOLTAGE_MIN 100
#define VOLTAGE_MAX 3300
   
#define 	FSR402_READ_TIMES		10  //薄膜压力传感器ADC循环读取次数
#define   	ADC_CHANNEL      		ADC_Channel_8	// ADC 通道宏定义

short Get_Temprate(void);			//获取内部温度传感器温度值
void pressure_sensor_init(void); //ADC通道初始化
u16  T_Get_Adc(void); //获得某个通道值  
u16  T_Get_Adc_Average(void);//得到某个通道10次采样的平均值 
long map(long x, long in_min, long in_max, long out_min, long out_max);
#endif 
