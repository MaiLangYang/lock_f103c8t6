#include "stepMotor.h"
#include "bsp_systick.h"

extern const uint8_t step_sequence[8];//8拍
extern const uint8_t double_four_phase_sequence[4];//双四拍

void MOTOR_GPIO_Config(void){
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(MOTOR_GPIO_CLK, ENABLE);
	GPIO_InitStructure.GPIO_Pin =  MOTOR_PIN_1 | MOTOR_PIN_2 | MOTOR_PIN_3 | MOTOR_PIN_4;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
  GPIO_Init(MOTOR_GPIO_PORT, &GPIO_InitStructure);
}

//步进电机转动函数
void StepperMotor_Step(int steps, int direction){
	int i,j;
	
	for(i = 0; i<steps;i++){//控制步数(脉冲)，
		for(j=0;j<8;j++){//控制一个完整的八拍驱动序列
			if(direction == 1){
				GPIO_Write(MOTOR_GPIO_PORT, double_four_phase_sequence[j]);//正转
			}
			else{
				GPIO_Write(MOTOR_GPIO_PORT, double_four_phase_sequence[7-j]);//反转
			}
			SysTick_Delay_ms(1);//八拍
			SysTick_Delay_ms(5);//双四拍
			//SysTick_Delay_us(5000);
		}
	}
}
