#include "ultrasonic.h"
#include "timer.h"
#include "bsp_systick.h"
#include "./dwt_delay/core_delay.h"
#include "bsp_usart.h"

/*****************辰哥单片机设计******************
											STM32
 * 文件			:	HC-SR04超声波传感器c文件                   
 * 版本			: V1.0
 * 日期			: 2024.8.27
 * MCU			:	STM32F103C8T6
 * 接口			:	见代码							
 * BILIBILI	:	辰哥单片机设计
 * CSDN			:	辰哥单片机设计
 * 作者			:	辰哥

**********************BEGIN***********************/

//超声波计数
u16 msHcCount;

void Ultrasonic_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStructure;
		
		RCC_APB2PeriphClockCmd (ULTRASONIC_GPIO_CLK, ENABLE );			// 打开连接 超声波传感器 的单片机引脚端口时钟
		GPIO_InitStructure.GPIO_Pin = ULTRASONIC_TRIG_GPIO_PIN;			// 配置连接 传感器TRIG 的单片机引脚模式
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;						// 设置为推挽输出
		GPIO_Init(ULTRASONIC_GPIO_PORT, &GPIO_InitStructure);				// 初始化 

		GPIO_InitStructure.GPIO_Pin = ULTRASONIC_ECHO_GPIO_PIN;			// 配置连接 传感器ECHO 的单片机引脚模式
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;				// 设置为浮空输入输入
		GPIO_Init(ULTRASONIC_GPIO_PORT, &GPIO_InitStructure);				// 初始化 
	
		//TIM1_Int_Init(1000-1,72-1);
	TIM3_Int_Init(1000-1,72-1);//换用定时器3试试
	//printf("Ultrasonic_Init初始化成功\r\n");
}


//打开定时器1
static void OpenTimerForHc()  
{
   //TIM_SetCounter(TIM1,0);
	TIM_SetCounter(TIM3,0);
   msHcCount = 0;
   //TIM_Cmd(TIM1, ENABLE); 
	TIM_Cmd(TIM3, ENABLE); 
}

//关闭定时器1
static void CloseTimerForHc()    
{
   //TIM_Cmd(TIM1, DISABLE); 
	TIM_Cmd(TIM3, DISABLE); 
}

//获取定时器1计数器值
u32 GetEchoTimer(void)
{
   u32 t = 0;
   t = msHcCount*1000;
   //t += TIM_GetCounter(TIM1);
   //TIM1->CNT = 0; 
		t += TIM_GetCounter(TIM3);
		TIM3->CNT = 0;
   Delay_ms(50);
   return t;
}

//通过定时器1计数器值推算距离
float UltrasonicGetLength(void)
{
   u32 t = 0;
   int i = 0;
   float lengthTemp = 0;
   float sum = 0;
	
   while(i!=5)
   {
      TRIG_Send = 1;      
      Delay_us(20);	 
      TRIG_Send = 0;
		 printf("-------------1----------\r\n");		
		 printf("ECHO state: %lu\r\n", ECHO_Reci);
		 
      while(ECHO_Reci == 0);
			
			printf("ECHO state: %lu\r\n", ECHO_Reci);		 
			printf("-------------2----------\r\n");		 
      OpenTimerForHc(); //打开定时器       
      i = i + 1;
      while(ECHO_Reci == 1);
		 printf("-------------3----------\r\n");
			
      CloseTimerForHc();        
      t = GetEchoTimer();        
      lengthTemp = ((float)t/58.0);//cm
      sum = lengthTemp + sum ;
        
    }
	 
	 
    lengthTemp = sum/i;
		//printf("距离测量成功\r\n");
		printf("超声波测距：%f cm\r\n", lengthTemp);
    return lengthTemp;
		
}


