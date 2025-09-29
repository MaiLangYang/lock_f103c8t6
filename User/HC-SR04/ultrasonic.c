#include "ultrasonic.h"
#include "timer.h"
#include "bsp_usart.h"
#include "./dwt_delay/core_delay.h"   
#include "bsp_led.h"

//定时器输入捕获方式检测echo引脚电平——方法不可行，PA12引脚默认复用为TIM1_ETR,即外部触发输入
//改用外部中断方式

// 全局变量
volatile uint32_t start_time = 0;  // 上升沿时间
volatile uint32_t end_time = 0;    // 下降沿时间
volatile uint32_t pulse_width = 0; // 脉冲宽度(us)
volatile uint8_t  echo_received = 0; // 回波接收标志

// 初始化HC-SR04
void hc_sr04_init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    
    
    // 使能GPIO和AFIO时钟
    RCC_APB2PeriphClockCmd(ULTRASONIC_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);
    
    // 配置TRIG引脚为推挽输出
    GPIO_InitStructure.GPIO_Pin = ULTRASONIC_TRIG_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(ULTRASONIC_GPIO_PORT, &GPIO_InitStructure);
    
    // 配置ECHO引脚为浮空输入
    GPIO_InitStructure.GPIO_Pin = ULTRASONIC_ECHO_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(ULTRASONIC_GPIO_PORT, &GPIO_InitStructure);
    
    // 配置EXTI线路
    GPIO_EXTILineConfig(ECHO_EXTI_PORT_SOURCE, ECHO_EXTI_PIN_SOURCE);
    
    // 配置EXTI
    EXTI_InitStructure.EXTI_Line = ECHO_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // 上升沿和下降沿都触发
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
    
    // 初始化TIM1用于计时
    TIM1_Int_Init();
}

// 触发超声波测距
void HC_SR04_Trigger(void) {
    // 确保TRIG引脚初始化为低电平
    GPIO_ResetBits(ULTRASONIC_GPIO_PORT, ULTRASONIC_TRIG_GPIO_PIN);
    Delay_us(2);
    
    // 发送至少10us的高电平脉冲
    GPIO_SetBits(ULTRASONIC_GPIO_PORT, ULTRASONIC_TRIG_GPIO_PIN);
    Delay_us(20);
    GPIO_ResetBits(ULTRASONIC_GPIO_PORT, ULTRASONIC_TRIG_GPIO_PIN);
    
    // 重置标志和计时器
    echo_received = 0;
    TIM_SetCounter(TIM1, 0);
}

//超声波测距模块
float hcsr04_data_show_task(void){
	u8 i =0;
	u8 measureTimes = 10;//测量10次求一均值
	float dis = 0.0;//存储超声波测量距离
	
	while(i != measureTimes){
		HC_SR04_Trigger();//触发trig引脚发送声波
		
		while(!echo_received){
			//添加超时处理
		}
		
		dis += (float)pulse_width * 0.034f / 2.0f;
		i++;
	}
	dis /= measureTimes;
	//printf("超声波测距: %.2f cm\r\n",dis);
	Delay_ms(500);
	
	if(dis < 40){//距离小于40，亮灯
		LED1_ON;//
	}
	else
		LED1_OFF;//
	
	return dis;
}



