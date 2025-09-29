#ifndef __TIMER_H
#define __TIMER_H
#include "stm32f10x.h"

/*舵机硬件连接
棕色（蓝色）--gnd
红色（红色）--3.3
橙色（黄色）--PB6
*/

/************通用定时器TIM参数定义，只限TIM2、3、4、5************/
// 当使用不同的定时器的时候，对应的GPIO是不一样的，这点要注意
// TIM1--超声波（计数）		TIM4--驱动舵机（PWM）		TIM3--接收指纹信息（计时）		TIM2--按键锁定（计时）

#define            GENERAL_TIM                   TIM4
#define            GENERAL_TIM_APBxClock_FUN     RCC_APB1PeriphClockCmd
#define            GENERAL_TIM_CLK               RCC_APB1Periph_TIM4
#define            GENERAL_TIM_Period            19999
#define            GENERAL_TIM_Prescaler         71
#define 					 TIMER_CHANNEL       					 TIM_OCMode_PWM1

// TIM4 输出比较通道1
#define            GENERAL_TIM_CH1_GPIO_CLK      RCC_APB2Periph_GPIOB
#define            GENERAL_TIM_CH1_PORT          GPIOB
#define            GENERAL_TIM_CH1_PIN           GPIO_Pin_6

void tim4_init(void);
void TIM3_Int_Init(u16 arr,u16 psc);
void tim2_init(u16 arr,u16 psc);
void TIM1_Int_Init(void);
#endif

