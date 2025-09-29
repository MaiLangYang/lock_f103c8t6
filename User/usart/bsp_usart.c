#include "bsp_usart.h"
#include "timer.h"

//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误   	
//u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
//接收状态
//bit15，	接收完成标志
//bit14，	接收到0x0d
//bit13~0，	接收到的有效字节数目
//u16 USART_RX_STA=0;       //接收状态标记

//串口接收缓存区 	
u8 USART1_RX_BUF[USART1_MAX_RECV_LEN]; 				//接收缓冲,最大USART1_MAX_RECV_LEN个字节.
u8 USART1_TX_BUF[USART1_MAX_SEND_LEN]; 			  //发送缓冲,最大USART1_MAX_SEND_LEN字节

//通过判断接收连续2个字符之间的时间差不大于10ms来决定是不是一次连续的数据.
//如果2个字符接收间隔超过10ms,则认为不是1次连续数据.也就是超过10ms没有接收到
//任何数据,则表示此次接收完毕.
//接收到的数据状态
//[15]:0,没有接收到数据;1,接收到了一批数据.
//[14:0]:接收到的数据长度
vu16 USART1_RX_STA=0; 

#if 1
//指纹模块配置
static void FINGER_USARTx_NVIC_Config(void){
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitStruct.NVIC_IRQChannel = FINGER_USART_IRQ;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
}

void finger_usartx_init(u32 bound){
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	
	FINGER_USART_GPIO_APBxClkCmd(FINGER_USART_GPIO_CLK, ENABLE);
	FINGER_USART_APBxClkCmd(FINGER_USART_CLK, ENABLE);
	
	//配置引脚
	//配置USART-TX引脚为复用推挽输出
	GPIO_InitStruct.GPIO_Pin = FINGER_USART_TX_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;				//复用推挽
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(FINGER_USART_TX_GPIO_PORT, &GPIO_InitStruct);
	//配置USART-RX引脚为浮空输入
	GPIO_InitStruct.GPIO_Pin = FINGER_USART_RX_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;			//浮空输入
	GPIO_Init(FINGER_USART_RX_GPIO_PORT, &GPIO_InitStruct);
	
	//配置串口
	USART_InitStruct.USART_BaudRate = bound;//一般设置为
	//字长8
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	//停止位1
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	//无校验位
	USART_InitStruct.USART_Parity = USART_Parity_No;
	//收发一起
	USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	//无硬件流
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Init(FINGER_USARTx, &USART_InitStruct);
	
	//中断配置
	FINGER_USARTx_NVIC_Config();
	//使能串口接收中断
	USART_ITConfig(FINGER_USARTx, USART_IT_RXNE, ENABLE);//使能接收中断
	//使能串口
	USART_Cmd(FINGER_USARTx, ENABLE);
	
	//加定时器的目的是什么
	TIM3_Int_Init(99,7199);		//10ms中断
	USART1_RX_STA=0;		//清零
	TIM_Cmd(TIM3,DISABLE);			//关闭定时器7
}

#elif 1
//串口调试
static void DEBUG_USARTx_NVIC_Config(void){
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitStruct.NVIC_IRQChannel = DEBUG_USART_IRQ;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
}

void DEBUG_USARTx_Init(u32 bound){
	GPIO_InitTypeDef GPIO_InitStruct;
	USART_InitTypeDef USART_InitStruct;
	
	DEBUG_USART_GPIO_APBxClkCmd(DEBUG_USART_GPIO_CLK, ENABLE);
	DEBUG_USART_APBxClkCmd(DEBUG_USART_CLK, ENABLE);
	
	//配置引脚
	//配置USART-TX引脚为复用推挽输出
	GPIO_InitStruct.GPIO_Pin = DEBUG_USART_TX_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;				//复用推挽
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(DEBUG_USART_TX_GPIO_PORT, &GPIO_InitStruct);
	//配置USART-RX引脚为浮空输入
	GPIO_InitStruct.GPIO_Pin = DEBUG_USART_RX_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;			//浮空输入
	GPIO_Init(DEBUG_USART_RX_GPIO_PORT, &GPIO_InitStruct);
	
	//配置串口
	USART_InitStruct.USART_BaudRate = bound;//
	//字长8
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	//停止位1
	USART_InitStruct.USART_StopBits = USART_StopBits_1;
	//无校验位
	USART_InitStruct.USART_Parity = USART_Parity_No;
	//收发一起
	USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	//无硬件流
	USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Init(DEBUG_USARTx, &USART_InitStruct);
	
	//中断配置
	DEBUG_USARTx_NVIC_Config();
	//使能串口接收中断
	USART_ITConfig(DEBUG_USARTx, USART_IT_RXNE, ENABLE);//使能接收中断
	//使能串口
	USART_Cmd(DEBUG_USARTx, ENABLE);
}

#endif

//发送一个字节的数据
void Usart_SendByte(USART_TypeDef* USARTx, uint8_t data){
	USART_SendData(USARTx,data);
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET );
}

//发送两个字节的数据，1个字==4个字节
void Usart_SendHalfWord(USART_TypeDef* USARTx, uint16_t data){
	uint8_t temp1,temp2;
	temp1 = (data & 0xff00) >> 8;
	temp2 = data & 0x00ff;
	
	USART_SendData(USARTx,temp1);
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET );
	USART_SendData(USARTx,temp2);
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET );
}

//发送元素类型为1字节的整形数组
void Usart_SendArray(USART_TypeDef* USARTx, uint8_t* array, uint8_t num){
	uint8_t i;
	for(i=0; i<num; i++){
		Usart_SendByte(USARTx,array[i]);
	}
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET );
}

//发送字符串
void Usart_SendString(USART_TypeDef* USARTx, uint8_t* ch){
	uint8_t i=0;
	do{
		Usart_SendByte(USARTx, *(ch+i));
		i++;
	}while( *(ch+i) != '\0' );
}

//重定向C库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f){
	USART_SendData(DEBUG_USARTx, (uint8_t)ch);
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET );
	return ch;
}

//重定向C库函数scanf到串口，重定向后可使用scanf、getchar等函数
int fgetc(FILE *f){
	
	while( USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_RXNE) == RESET );
	return (int)USART_ReceiveData(DEBUG_USARTx);
}

