#ifndef __STEPMOTOR_H
#define __STEPMOTOR_H

#include "stm32f10x.h"

// 定义步进电机控制引脚
#define MOTOR_PIN_1 GPIO_Pin_0
#define MOTOR_PIN_2 GPIO_Pin_1
#define MOTOR_PIN_3 GPIO_Pin_2
#define MOTOR_PIN_4 GPIO_Pin_3

#define MOTOR_GPIO_PORT GPIOA
 
#define MOTOR_GPIO_CLK RCC_APB2Periph_GPIOA


void MOTOR_GPIO_Config(void);
void StepperMotor_Step(int steps, int direction);
#endif/*__STEPMOTOR_H*/
