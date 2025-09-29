#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"
#include "bsp_systick.h"

#define ON 1
#define OFF 0
//G——绿色
#define LED0_G_GPIO_PORT GPIOB
#define LED0_G_GPIO_PIN GPIO_Pin_0
#define LED0_G_GPIO_CLK RCC_APB2Periph_GPIOB

//B——蓝色
#define LED1_B_GPIO_PORT GPIOB
#define LED1_B_GPIO_PIN GPIO_Pin_5
#define LED1_B_GPIO_CLK RCC_APB2Periph_GPIOC

//R——红色
#define LED5_R_GPIO_PORT GPIOB
#define LED5_R_GPIO_PIN GPIO_Pin_5
#define LED5_R_GPIO_CLK RCC_APB2Periph_GPIOB


//使用标准固件库操作LED灯
#define LED_G(a) if(a==1)	GPIO_ResetBits(LED0_G_GPIO_PORT, LED0_G_GPIO_PIN);\
								 else	GPIO_SetBits(LED0_G_GPIO_PORT, LED0_G_GPIO_PIN);
#define LED_B(a) if(a==1)	GPIO_ResetBits(LED1_B_GPIO_PORT, LED1_B_GPIO_PIN);\
								 else	GPIO_SetBits(LED1_B_GPIO_PORT, LED1_B_GPIO_PIN);
#define LED_R(a) if(a==1)	GPIO_ResetBits(LED5_R_GPIO_PORT, LED5_R_GPIO_PIN);\
								 else	GPIO_SetBits(LED5_R_GPIO_PORT, LED5_R_GPIO_PIN);
								 
//使用寄存器直接控制LED灯
#define digitalHi(p,i)			{p->BSRR = i;}			//输出高电平
#define digitalLo(p,i)			{p->BRR = i;}			//输出低电平
#define digitalToggle(p,i)	{p->ODR ^= i;}			//状态反转


#define LED1_TOGGLE		digitalToggle(LED1_B_GPIO_PORT,LED1_B_GPIO_PIN)
#define LED1_OFF			digitalHi(LED1_B_GPIO_PORT,LED1_B_GPIO_PIN)
#define LED1_ON 			digitalLo(LED1_B_GPIO_PORT,LED1_B_GPIO_PIN)


void led_init(void);
void LED_G_ON(void);
void LED_G_Toggle(void);
void LED_G_Twinkle(void);
#endif		/*__BSP_LED_H*/
