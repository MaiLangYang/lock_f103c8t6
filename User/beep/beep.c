#include "beep.h"

void beep_init(void){
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);
	
	//1、配置GPIO为
	GPIO_InitStructure.GPIO_Pin = BEEP_GPIO_PIN;															
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);
	
	//BEEP(0);
	//GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN);
	GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN);//初始化为高电平
}

