/**
  ******************************************************************************
  * @file    Project/STM32F10x_StdPeriph_Template/stm32f10x_it.c
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x_it.h"
#include "bsp_usart.h"
#include "OLED.h"
#include "key.h"
#include "bsp_systick.h"
#include "bsp_esp8266.h"
#include "bsp_esp8266_mqtt.h"
#include "ultrasonic.h"


extern u8 door_open_flag, door_close_flag;//判断门锁是否打开		判断门锁是否关闭
extern u16 door_time_cnt;//统计门锁打开时间
extern u8 g_key;
extern bool flag_door;
u16 waitTimeCnt = 0;//键盘锁定计时
extern u8 waitTimeFlag;//锁定计时标志位
extern OperationState current_state;
extern void menu_unlock(void);

uint16_t publish_task_time=0;//发布任务计时计数值
extern uint8_t publish_flag;//发布任务标志
extern uint8_t mqtt_flag;	//mqtt连接标志
extern volatile uint8_t ucTcpClosedFlag;

extern uint32_t start_time;  // 上升沿时间
extern uint32_t end_time;    // 下降沿时间
extern uint32_t pulse_width; // 脉冲宽度(us)
extern uint8_t  echo_received; // 回波接收标志


/** @addtogroup STM32F10x_StdPeriph_Template
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
//设置云平台更新测量距离的时间
void SysTick_Handler(void)
{
	if(mqtt_flag == 1)//mqtt已连接
  {
      publish_task_time++;
      if (publish_task_time == 2000)   //1ms中断1次，那么就是5s发布一次数据
      {
          publish_task_time=0;
          publish_flag =1;
      }   
  }
	
	//设置开锁时间5s
	if(door_open_flag == 1)	door_time_cnt++;
//	if(flag_door == 1 && door_time_cnt == 2000){//设置云平台上门锁开锁显示时间
//		flag_door = 0;
//	}
	if(door_time_cnt == 4000){
		door_close_flag =1;
		door_time_cnt = 0;
	}
	
}

//ESP8266中断处理函数
void macESP8266_USART_INT_FUN(void)
{	
	uint8_t ucCh;
	
	if ( USART_GetITStatus ( macESP8266_USARTx, USART_IT_RXNE ) != RESET )
	{
		ucCh  = USART_ReceiveData( macESP8266_USARTx );
		
		if ( strEsp8266_Fram_Record .InfBit .FramLength < ( RX_BUF_MAX_LEN - 1 ) )                       //预留1个字节写结束符
			strEsp8266_Fram_Record .Data_RX_BUF [ strEsp8266_Fram_Record .InfBit .FramLength ++ ]  = ucCh;

	}
	 	 
	if ( USART_GetITStatus( macESP8266_USARTx, USART_IT_IDLE ) == SET )                                         //数据帧接收完毕
	{
    strEsp8266_Fram_Record .InfBit .FramFinishFlag = 1;
		
		ucCh = USART_ReceiveData( macESP8266_USARTx );                                                              //由软件序列清除中断标志位(先读USART_SR，然后读USART_DR)
	
		ucTcpClosedFlag = strstr ( strEsp8266_Fram_Record .Data_RX_BUF, "CLOSED\r\n" ) ? 1 : 0;
        if(mqtt_flag ==1 )//mqtt已连接下
        {
            ESP8266_MQTT_RECV();//判断是否接收LED控制数据
        }
  }	

}

#if 1
//AS608中断处理函数
void FINGER_USART_IRQ_Handler(void)
{
	u8 res;	      
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)//接收到数据
	{	 
		res = USART_ReceiveData(USART1);		 
		if((USART1_RX_STA&(1<<15))==0)//接收完的一批数据,还没有被处理,则不再接收其他数据
		{ 
			if(USART1_RX_STA < USART1_MAX_RECV_LEN)	//还可以接收数据
			{
				TIM_SetCounter(TIM3,0);			//计数器清空          		
				if(USART1_RX_STA==0) 				//使能定时器3的中断 
				{
					TIM_Cmd(TIM3,ENABLE);//使能定时器3
				}
				USART1_RX_BUF[USART1_RX_STA++] = res;	//记录接收到的值	 
			}else 
			{
				USART1_RX_STA|=1<<15;				//强制标记接收完成
			} 
		}
	}  				 											 
}


//定时器3中断服务程序		    
void TIM3_IRQHandler(void)
{ 	
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)//是更新中断
	{	 			   
		USART1_RX_STA |= 1<<15;	//标记接收完成
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);  //清除TIM3更新中断标志    
		TIM_Cmd(TIM3, DISABLE);  //关闭TIM3 
	}	    
}
#elif 1
//这里如果是仅用于串口调试，代码不需要这么复杂
void DEBUG_USART_IRQ_Handler(void)
{
  uint8_t ucCh;
	if ( USART_GetITStatus ( DEBUG_USARTx, USART_IT_RXNE ) != RESET )
	{
		ucCh  = USART_ReceiveData( DEBUG_USARTx );
		
		if ( strUSART_Fram_Record .InfBit .FramLength < ( RX_BUF_MAX_LEN - 1 ) )                       //预留1个字节写结束符
			   strUSART_Fram_Record .Data_RX_BUF [ strUSART_Fram_Record .InfBit .FramLength ++ ]  = ucCh;

	}
	 	 
	if ( USART_GetITStatus( DEBUG_USARTx, USART_IT_IDLE ) == SET )                                         //数据帧接收完毕
	{
    strUSART_Fram_Record .InfBit .FramFinishFlag = 1;		
		
		ucCh = USART_ReceiveData( DEBUG_USARTx );                                                              //由软件序列清除中断标志位(先读USART_SR，然后读USART_DR)	
  }
}

#endif

//定时器2中断服务程序		    
void TIM2_IRQHandler(void)   
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)  
    {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);  
        waitTimeCnt ++;
				//printf("TIM2 IRQ: cnt=%d\r\n", waitTimeCnt); // 调试输出
        // 1s进入一次中断，waitTime==60即实现1分钟锁定
        if (waitTimeCnt >= 6000) //这里进入中断的时间有问题
        {
            TIM_Cmd(TIM2, DISABLE);  // 关闭定时器2
            waitTimeCnt = 0;  // 重置计数器
						waitTimeFlag = 1;//1分钟计时完成						
        }
    }
}

// 超声波模块中断处理函数
void EXTI15_10_IRQHandler(void) {
    if (EXTI_GetITStatus(ECHO_EXTI_LINE) != RESET) {
        if (GPIO_ReadInputDataBit(ULTRASONIC_GPIO_PORT, ULTRASONIC_ECHO_GPIO_PIN) == SET) {
            // 上升沿：记录开始时间
            start_time = TIM_GetCounter(TIM1);
        } else {
            // 下降沿：记录结束时间并计算脉冲宽度
            end_time = TIM_GetCounter(TIM1);
            pulse_width = end_time - start_time;
            echo_received = 1; // 设置接收完成标志
        }
        
        // 清除中断标志
        EXTI_ClearITPendingBit(ECHO_EXTI_LINE);
    }
}

#if 1
//
void EXTI0_IRQHandler(void)
{
  u8 i;
  Delay_ms(25);

  if (PAin(0)==0) //
  {
    EXTIX0_3_disable();//关闭矩阵键盘的中断

    for (i=4; i<8; i++)
    {
      GPIO_SetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);
      PAout(i)=0;
      Delay_ms(25);

      if (PAin(0)==0)
      {
        switch (i)
        {
          case (4):
            g_key = 14;//修改密码
            break;

          case (5):
            g_key = 24; //删除
            break;

          case (6):
            g_key = 34;//密码输入
            break;

          case (7):
            g_key = 44;//回退
            break;

          default:
            g_key = 111;
        }
      }
    }
    GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);//置为低电平
    EXTIX0_3_enable();
  }

  EXTI_ClearITPendingBit(EXTI_Line0);//清除中断标志位*/

}

void EXTI1_IRQHandler(void)
{
  u8 i;
  Delay_ms(25);

  if (PAin(1)==0) //第一行
  {
    EXTIX0_3_disable();//关闭矩阵键盘的中断

    for (i=4; i<8; i++)
    {
      GPIO_SetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);
      PAout(i)=0;
      Delay_ms(25);

      if (PAin(1)==0)
      {
        switch (i)
        {
          case (4):
            g_key = 3;//
            break;

          case (5):
            g_key = 6; //
            break;

          case (6):
            g_key = 9;//
            break;

          case (7):
            g_key = 43;//OK
            break;

          default:
            g_key = 111;
        }
      }
    }
    GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);//置为低电平
    EXTIX0_3_enable();
		
		//printf("EXTI1 g_key value: %d\n", g_key);
  }

  EXTI_ClearITPendingBit(EXTI_Line1);//清除中断标志位*/

}

void EXTI2_IRQHandler(void)
{
  u8 i;
  Delay_ms(25);

  if (PAin(2)==0) //第一行
  {
    EXTIX0_3_disable();//关闭矩阵键盘的中断

    for (i=4; i<8; i++)
    {
      GPIO_SetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);
      PAout(i)=0;
      Delay_ms(25);

      if (PAin(2)==0)
      {
        switch (i)
        {
          case (4):
            g_key = 2;//
            break;

          case (5):
            g_key = 5; //
            break;

          case (6):
            g_key = 8;//
            break;

          case (7):
            g_key = 0;
            break;

          default:
            g_key = 111;
        }
      }
    }
    GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);//置为低电平
    EXTIX0_3_enable();
		
		//printf("EXTI2 g_key value: %d\n", g_key);
  }

  EXTI_ClearITPendingBit(EXTI_Line2);//清除中断标志位*/

}

void EXTI3_IRQHandler(void)
{
  u8 i;
  Delay_ms(25);

  if (PAin(3)==0) //第一行
  {
    EXTIX0_3_disable();//关闭矩阵键盘的中断

    for (i=4; i<8; i++)
    {
      GPIO_SetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);
      PAout(i)=0;//逐行设置低电平
      Delay_ms(25);

      if (PAin(3)==0)
      {
        switch (i)
        {
          case (4):
            g_key = 1;//
            break;

          case (5):
            g_key = 4; //
            break;

          case (6):
            g_key = 7;//
            break;

          case (7):
            g_key = 41;//安全模式
            break;

          default:
            g_key = 111;
        }
      }
    }
    GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);//置为低电平
    EXTIX0_3_enable();
		
		//printf("EXTI3 g_key value: %d\n", g_key);
  }

  EXTI_ClearITPendingBit(EXTI_Line3);//清除中断标志位*/

}
#endif

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/**
  * @}
  */


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
