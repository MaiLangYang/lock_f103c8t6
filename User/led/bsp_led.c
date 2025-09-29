#include "bsp_led.h"
#include "./dwt_delay/core_delay.h"

void led_init(void){
	GPIO_InitTypeDef GPIO_InitStruct;
	//开启GPIO三个LED引脚的时钟
	RCC_APB2PeriphClockCmd(LED1_B_GPIO_CLK, ENABLE);
	
	
	//配置PB1引脚并初始化
	GPIO_InitStruct.GPIO_Pin = LED1_B_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED1_B_GPIO_PORT,&GPIO_InitStruct);
	
	//关闭所有LED灯
	
	GPIO_ResetBits(LED1_B_GPIO_PORT, LED1_B_GPIO_PIN);//
}

void LED_G_ON(void){
	digitalLo(LED0_G_GPIO_PORT,LED0_G_GPIO_PIN);
}

void LED_G_Toggle(void){
	digitalToggle(LED0_G_GPIO_PORT,LED0_G_GPIO_PIN);
}

void LED_G_Twinkle(void){
	digitalLo(LED0_G_GPIO_PORT,LED0_G_GPIO_PIN);
	Delay_ms(10);
	digitalHi(LED0_G_GPIO_PORT,LED0_G_GPIO_PIN);
}
