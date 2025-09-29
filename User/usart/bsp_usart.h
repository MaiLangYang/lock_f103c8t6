#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "stm32f10x.h"
#include "stdio.h"
//注意：指纹模块和串口调试共用串口1，二者不能共用

/*指纹模块硬件连接
USB转TTL		--		MCU
GND(灰色--黄色)--GND
RXD(紫色--橙色)--PB10
TXD(蓝色--红色)--PB11
3V3(绿色--棕色)--3V3
*/

//#define USART_REC_LEN  			200  	//定义最大接收字节数 200
//#define EN_USART1_RX 			1		//使能（1）/禁止（0）串口1接收
	  	
//extern u8  USART_RX_BUF[USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
//extern u16 USART_RX_STA;         		//接收状态标记	


#define USART1_MAX_RECV_LEN		400					//最大接收缓存字节数
#define USART1_MAX_SEND_LEN		400					//最大发送缓存字节数
#define USART1_RX_EN 			1					//0,不接收;1,接收.

extern u8  USART1_RX_BUF[USART1_MAX_RECV_LEN]; 		//接收缓冲,最大USART3_MAX_RECV_LEN字节
extern u8  USART1_TX_BUF[USART1_MAX_SEND_LEN]; 		//发送缓冲,最大USART3_MAX_SEND_LEN字节
extern vu16 USART1_RX_STA;   						//接收数据状态

//串口1-指纹模块
#define FINGER_USARTx 									USART1
#define FINGER_USART_CLK 								RCC_APB2Periph_USART1
#define FINGER_USART_APBxClkCmd 				RCC_APB2PeriphClockCmd
//#define DEBUG_USART_BAUDRATE					115200

//USART		GPIO	引脚宏定义
#define FINGER_USART_GPIO_CLK 					RCC_APB2Periph_GPIOA
#define FINGER_USART_GPIO_APBxClkCmd 		RCC_APB2PeriphClockCmd
				
#define FINGER_USART_TX_GPIO_PIN 				GPIO_Pin_9
#define FINGER_USART_TX_GPIO_PORT				GPIOA
#define FINGER_USART_RX_GPIO_PIN 				GPIO_Pin_10
#define FINGER_USART_RX_GPIO_PORT				GPIOA
				
#define FINGER_USART_IRQ								USART1_IRQn
#define FINGER_USART_IRQ_Handler				USART1_IRQHandler


//串口调试
#define DEBUG_USARTx 									USART1
#define DEBUG_USART_CLK 							RCC_APB2Periph_USART1
#define DEBUG_USART_APBxClkCmd 				RCC_APB2PeriphClockCmd
//#define DEBUG_USART_BAUDRATE				115200
                                      
//USART		GPIO	引脚宏定义            
#define DEBUG_USART_GPIO_CLK 					RCC_APB2Periph_GPIOA
#define DEBUG_USART_GPIO_APBxClkCmd 	RCC_APB2PeriphClockCmd
                                      
#define DEBUG_USART_TX_GPIO_PIN 			GPIO_Pin_9
#define DEBUG_USART_TX_GPIO_PORT			GPIOA
#define DEBUG_USART_RX_GPIO_PIN 			GPIO_Pin_10
#define DEBUG_USART_RX_GPIO_PORT			GPIOA
                                      
#define DEBUG_USART_IRQ								USART1_IRQn
#define DEBUG_USART_IRQ_Handler				USART1_IRQHandler

//void NVIC_Config(void);
void finger_usartx_init(u32 bound);
void DEBUG_USARTx_Init(u32 bound);
void Usart_SendByte(USART_TypeDef* USARTx, uint8_t data);
void Usart_SendHalfWord(USART_TypeDef* USARTx, uint16_t data);
void Usart_SendArray(USART_TypeDef* USARTx, uint8_t* array, uint8_t num);
void Usart_SendString(USART_TypeDef* USARTx, uint8_t* ch);
int fputc(int ch, FILE *f);
int fgetc(FILE *f);
	
#endif 		/*__BSP_USART_H*/
