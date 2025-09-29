#include "bsp_esp8266_test.h"
#include "bsp_esp8266.h"
#include "bsp_SysTick.h"
#include <stdio.h>  
#include <string.h>  
#include <stdbool.h>
#include "bsp_led.h"
#include "bsp_esp8266_mqtt.h"
#include "ultrasonic.h"

#define LED_CMD_NUMBER   4
char *ledCmd[LED_CMD_NUMBER] = { "LED1_ON", "LED2_ON", "LED3_ON", "LED_ALLOFF" };

extern bool flag_door;//门锁状态
extern bool lockCountFlag;//开锁失败报警标志位
extern bool force_alarm_flag;//压力模块报警标志

volatile uint8_t ucTcpClosedFlag = 0;//与服务器建立连接标志位

/**
  * @brief  获取网络调试助手和串口调试助手发来的信息
  * @param  无
  * @retval 无
  */
void Get_ESP82666_Cmd( char * cmd)
{
	uint8_t i;
	for(i = 0;i < LED_CMD_NUMBER; i++)
	{
     if(( bool ) strstr ( cmd, ledCmd[i] ))
		 break;
	}
	switch(i)
    {
      case 0:
        //LED1_ON;
				LED1_OFF;
        break;
      
      case 1:
        //LED2_ON;
				//LED2_OFF;
        break;
      
      case 2:
        //LED3_ON;
				//LED3_OFF
        break;
      
      case 3:
//        LED1_OFF
//        LED2_OFF;
//        LED3_OFF;
					LED1_ON
			    //LED2_ON;
			    //LED3_ON;
        break;
      
      default:
        break;      
    }   
}


/**
  * @brief  ESP8266 StaTcpClient Unvarnish 配置测试函数
  * @param  无
  * @retval 无
  */
void ESP8266_StaTcpClient_Unvarnish_ConfigTest(void)
{
    //printf( "\r\n正在配置 ESP8266 ......\r\n" );
    //printf( "\r\n使能 ESP8266 ......\r\n" );
    macESP8266_CH_ENABLE();
    while( ! ESP8266_AT_Test() );
    
//    ESP8266_Cmd ( "AT+CIPSERVER=0", "OK", NULL, 5000 );    
    //printf( "\r\n禁止多连接 ......\r\n" );
    while( ! ESP8266_Enable_MultipleId ( DISABLE ) );
    
    //printf( "\r\n正在配置工作模式 STA ......\r\n" );
    while( ! ESP8266_Net_Mode_Choose ( STA ) );
    while( ! ESP8266_DHCP_CUR () );
    
    
    //printf( "\r\n正在连接 WiFi ......\r\n" );
    while( ! ESP8266_JoinAP ( macUser_ESP8266_ApSsid, macUser_ESP8266_ApPwd ) );	
    
    //以下使用MQTT AT指令实现连接
    //printf( "\r\n正在配置MQTT ......\r\n" );
    while( !ESP8266_MQTT_USERCFG ());
    
    //printf( "\r\n正在连接MQTT ......\r\n" );
    while( !ESP8266_MQTT_CONN ());
    
    //printf( "\r\n正在订阅MQTT ......\r\n" );
    while( !ESP8266_MQTT_SUB ());
    
    mqtt_flag = 1;//mqtt已连接
    //printf( "\r\n配置 ESP8266 完毕\r\n" );
    //printf("等待接收MQTT LED控制数据\r\n");
    
}


/**
  * @brief  ESP8266 发送HC-SR04数据测试函数
  * @param  无
  * @retval 无
  */
void ESP8266_SendDataTest(void)
{
    //读取
		float distance = hcsr04_data_show_task();
    //printf("\r\n\r\n读取成功!\r\n开锁报警%d\r\n距离为%f\r\n防拆状态为%d\r\n门锁状态%d\r\n", 
		//lockCountFlag, distance,force_alarm_flag, flag_door);
    
    //printf( "\r\n正在发布消息 ......\r\n" );
    
    //发布数据
    ESP8266_MQTT_PUB(lockCountFlag, distance, force_alarm_flag, flag_door);
		
}


