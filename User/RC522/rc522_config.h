
#ifndef __RC522_CONFIG_H
#define __RC522_CONFIG_H

#include "stm32f10x.h"

/*硬件连接
红色--3.3     棕色--PB4     黑色--GND     白色--不接
黑色--PB1     白色--PB7     灰色--PB8     紫色--PB9
*/

/*********************************** RC522 引脚定义 *********************************************/
//RC522模块有除了电源还有6个数据引脚，其中IRQ不需要使用，悬空即可，剩下的5个数据引脚连接如下：
//如果RC522需要修改与STM32的连接，则修改这些IO即可，但必须连接到STM32的SPI引脚
//片选，即RC522模块的SDA引脚
#define               RC522_GPIO_CS_CLK_FUN                  RCC_APB2PeriphClockCmd
#define               RC522_GPIO_CS_CLK                      RCC_APB2Periph_GPIOB
#define               RC522_GPIO_CS_PORT                      GPIOB
#define               RC522_GPIO_CS_PIN                       GPIO_Pin_9
#define               RC522_GPIO_CS_Mode                      GPIO_Mode_Out_PP

//时钟，即RC522模块的SCK引脚,接STM32的SPI的SCK引脚
#define               RC522_GPIO_SCK_CLK_FUN                 RCC_APB2PeriphClockCmd
#define               RC522_GPIO_SCK_CLK                     RCC_APB2Periph_GPIOB
#define               RC522_GPIO_SCK_PORT                   GPIOB
#define               RC522_GPIO_SCK_PIN                      GPIO_Pin_8
#define               RC522_GPIO_SCK_Mode                   GPIO_Mode_Out_PP

// 数据输入，即即RC522模块的MOSI引脚，接STM32的SPI的MOSI引脚
#define               RC522_GPIO_MOSI_CLK_FUN                RCC_APB2PeriphClockCmd
#define               RC522_GPIO_MOSI_CLK                    RCC_APB2Periph_GPIOB
#define               RC522_GPIO_MOSI_PORT                    GPIOB
#define               RC522_GPIO_MOSI_PIN                   	GPIO_Pin_7
#define               RC522_GPIO_MOSI_Mode                    GPIO_Mode_Out_PP

// 数据输出，即即RC522模块的MISO引脚，接STM32的SPI的MISO引脚
#define               RC522_GPIO_MISO_CLK_FUN                RCC_APB2PeriphClockCmd
#define               RC522_GPIO_MISO_CLK                    RCC_APB2Periph_GPIOB
#define               RC522_GPIO_MISO_PORT                    GPIOB
#define               RC522_GPIO_MISO_PIN                     GPIO_Pin_1
#define               RC522_GPIO_MISO_Mode                    GPIO_Mode_IN_FLOATING

//复位，即即RC522模块的RST引脚，接STM32的普通IO即可
#define               RC522_GPIO_RST_CLK_FUN                 RCC_APB2PeriphClockCmd
#define               RC522_GPIO_RST_CLK                     RCC_APB2Periph_GPIOB
#define               RC522_GPIO_RST_PORT                     GPIOB
#define               RC522_GPIO_RST_PIN                      GPIO_Pin_4
#define               RC522_GPIO_RST_Mode                     GPIO_Mode_Out_PP



/*********************************** RC522 函数宏定义*********************************************/
#define          RC522_CS_Enable()         GPIO_ResetBits ( RC522_GPIO_CS_PORT, RC522_GPIO_CS_PIN )
#define          RC522_CS_Disable()        GPIO_SetBits ( RC522_GPIO_CS_PORT, RC522_GPIO_CS_PIN )

#define          RC522_Reset_Enable()      GPIO_ResetBits( RC522_GPIO_RST_PORT, RC522_GPIO_RST_PIN )
#define          RC522_Reset_Disable()     GPIO_SetBits ( RC522_GPIO_RST_PORT, RC522_GPIO_RST_PIN )

#define          RC522_SCK_0()             GPIO_ResetBits( RC522_GPIO_SCK_PORT, RC522_GPIO_SCK_PIN )
#define          RC522_SCK_1()             GPIO_SetBits ( RC522_GPIO_SCK_PORT, RC522_GPIO_SCK_PIN )

#define          RC522_MOSI_0()            GPIO_ResetBits( RC522_GPIO_MOSI_PORT, RC522_GPIO_MOSI_PIN )
#define          RC522_MOSI_1()            GPIO_SetBits ( RC522_GPIO_MOSI_PORT, RC522_GPIO_MOSI_PIN )

#define          RC522_MISO_GET()          GPIO_ReadInputDataBit ( RC522_GPIO_MISO_PORT, RC522_GPIO_MISO_PIN )



/*********************************** 函数 *********************************************/
void             rc522_init(void);

#endif /* __RC522_CONFIG_H */

