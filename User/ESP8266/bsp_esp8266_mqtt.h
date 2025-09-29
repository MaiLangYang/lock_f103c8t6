#ifndef __BSP_ESP8266_MQTT_H
#define __BSP_ESP8266_MQTT_H

#include "./common/common.h"
#include <stdio.h>  
#include <string.h>  
#include <stdbool.h>
#include "./dwt_delay/core_delay.h"
#include "./led/bsp_led.h" 
#include "./ESP8266/bsp_esp8266.h"

extern int led_value;//led开关值
extern uint8_t mqtt_flag;//mqtt连接标志


bool ESP8266_MQTT_USERCFG ( void );
bool ESP8266_MQTT_CONN ( void );
bool ESP8266_MQTT_SUB ( void );
bool ESP8266_MQTT_PUB ( bool lockAlarm, float distance, bool ForcedAlarmSwitch, bool lockState );
bool ESP8266_MQTT_RECV( void );


#endif /* __BSP_ESP8266_MQTT_H */


