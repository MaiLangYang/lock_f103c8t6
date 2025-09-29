#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"
#include <stdio.h>
#include "stdbool.h"

// 定义行引脚
#define ROW_GPIO_PORT 	GPIOA
#define ROW_GPIO_CLK 		RCC_APB2Periph_GPIOA
#define ROW_PIN_0 			GPIO_Pin_4
#define ROW_PIN_1 			GPIO_Pin_5
#define ROW_PIN_2 			GPIO_Pin_6
#define ROW_PIN_3 			GPIO_Pin_7

// 定义列引脚
#define COL_GPIO_PORT 	GPIOA
#define COL_GPIO_CLK 		RCC_APB2Periph_GPIOA
#define COL_PIN_0 			GPIO_Pin_0
#define COL_PIN_1 			GPIO_Pin_1
#define COL_PIN_2 			GPIO_Pin_2
#define COL_PIN_3 			GPIO_Pin_3

#define KEY_ON 1
#define KEY_OFF 0

#define passwordSize 4				//定义密码长度

// 定义操作状态枚举
typedef enum
{
  STATE_NORMAL,  // 正常状态
  STATE_UNLOCK_MENU,  // 解锁菜单状态
  STATE_INPUT_PASSWORD,  // 输入密码状态
	STATE_MOD_PASSWORD			//修改密码或添加指纹
} OperationState;

void NVICx_Init(void);
void key_init(void);
void EXTIX0_3_disable(void);
void EXTIX0_3_enable(void);
bool checkPasscode(void);//密码开锁
void waitEnter(void);
void handle_key_input(void);//处理按键输入
void showWaitTime(void);//屏幕锁定
//char read_key(void);
#endif		/*__KEY_H*/
