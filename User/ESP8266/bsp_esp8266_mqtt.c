#include "./ESP8266/bsp_esp8266_mqtt.h"
#include "./ESP8266/bsp_esp8266_test.h"

int led_value = 0;//led开关值
uint8_t mqtt_flag = 0;//mqtt连接标志
extern bool lockCountFlag, flag_door, force_alarm_flag;

/*
 * 函数名：ESP8266_MQTT_USERCFG
 * 描述  ：WF-ESP8266模块进行MQTT的用户配置
 * 输入  ：无
 * 返回  : 1，配置成功
 *         0，配置失败
 * 调用  ：被外部调用
 */
bool ESP8266_MQTT_USERCFG ( void )
{
	char cStr [300];
	
	sprintf ( cStr, "AT+MQTTUSERCFG=0,1,\"%s\",\"%s\",\"%s\",0,0,\"\"", MQTT_CLIENT_ID,MQTT_USER_NAME,MQTT_PASSWD );
	
	return ESP8266_Cmd ( cStr, "OK", 0, 500 );
	
}

/*
 * 函数名：ESP8266_MQTT_CONN
 * 描述  ：WF-ESP8266模块进行MQTT的连接配置
 * 输入  ：无
 * 返回  : 1，配置成功
 *         0，配置失败
 * 调用  ：被外部调用
 */
bool ESP8266_MQTT_CONN ( void )
{
	char cStr [200];
	
	sprintf ( cStr, "AT+MQTTCONN=0,\"%s\",1883,0", MQTT_BROKERADDRESS );
	
	return ESP8266_Cmd ( cStr, "OK", 0, 500 );
	
}

/*
 * 函数名：ESP8266_MQTT_SUB
 * 描述  ：WF-ESP8266模块进行MQTT的信息订阅
 * 输入  ：无
 * 返回  : 1，配置成功
 *         0，配置失败
 * 调用  ：被外部调用
 */
bool ESP8266_MQTT_SUB ( void )
{
	char cStr [200];
	
	sprintf ( cStr, "AT+MQTTSUB=0,\"%s\",0", MQTT_SUBSCRIBE_TOPIC );
	
	return ESP8266_Cmd ( cStr, "OK", 0, 500 );
	
}

/*
 * 函数名：ESP8266_MQTT_PUB
 * 描述  ：WF-ESP8266模块进行MQTT的信息推送
 * 输入  ：无
 * 返回  : 1，配置成功
 *         0，配置失败
 * 调用  ：被外部调用
 */
bool ESP8266_MQTT_PUB ( bool lockAlarm, float distance, bool ForcedAlarmSwitch, bool lockState )
{
	char cStr [200];

	sprintf ( cStr, "AT+MQTTPUB=0,\"%s\",\"\
	{\\\"params\\\":{\\\"lockAlarm\\\":%d\\,\\\"distance\\\":%f\\,\\\"ForcedAlarmSwitch\\\":%d\\,\\\"lockState\\\":%d\\}\\,\
	\\\"version\\\":\\\"1.0.0\\\"}\",0,0", MQTT_PUBLISH_TOPIC, lockAlarm, distance, ForcedAlarmSwitch, lockState );

	/*
	sprintf(cStr, "AT+MQTTPUB=0,\"%s\",\"{\
    \"params\":{\
        \"lockAlarm\":%d,\
        \"distance\":%f,\
        \"ForcedAlarmSwitch\":%d,\
        \"lockState\":%d\
    },\
    \"version\":\"1.0.0\"\
	}\",0,0", 
	MQTT_PUBLISH_TOPIC, lockAlarm, distance, ForcedAlarmSwitch, lockState);
	*/
	return ESP8266_Cmd ( cStr, "OK", 0, 500 );
	
}

/*
 * 函数名：ESP8266_MQTT_RECV
 * 描述  ：ESP8266模块接收MQTT传来的数据，并且解析
 * 输入  ：无
 * 返回  : 1，配置成功
 *         0，配置失败
 * 调用  ：被外部调用
 */
bool ESP8266_MQTT_RECV( void )
{
	char pRecStr[20] = {0};
  char* found_str = 0;
	int value = 0;
	
  if ( ucTcpClosedFlag )                     //检测是否失去连接，需退出透传模式才能接收到
  {
      mqtt_flag = 0;//mqtt断开
      printf("服务器断开\r\n"); 
      while(1);  
  } 

	// 添加JSON解析头
  if(strstr(strEsp8266_Fram_Record.Data_RX_BUF, "{"))
  {
      strEsp8266_Fram_Record.Data_RX_BUF[strEsp8266_Fram_Record.InfBit.FramLength] = '\0';
      
      // 解析开锁报警控制命令
      sprintf(pRecStr, "\"lockAlarm\":");
      found_str = strstr(strEsp8266_Fram_Record.Data_RX_BUF, pRecStr);
      if (found_str != NULL) 
      {
          sscanf(found_str + strlen(pRecStr), "%d", &value);
          printf("lockAlarm控制: %d\n", value);
          if(value == 1) lockCountFlag = 1; //同步报警标志位
					else lockCountFlag = 0;
      }
      
      // 解析门锁控制命令
      sprintf(pRecStr, "\"lockState\":");
      found_str = strstr(strEsp8266_Fram_Record.Data_RX_BUF, pRecStr);
      if (found_str != NULL) 
      {
          sscanf(found_str + strlen(pRecStr), "%d", &value);
          printf("lockState: %d\n", value);
          if(value == 1) flag_door = 1; 
					else flag_door = 0;
      }
      
      // 解析强拆报警控制命令
      sprintf(pRecStr, "\"ForcedAlarmSwitch\":");
      found_str = strstr(strEsp8266_Fram_Record.Data_RX_BUF, pRecStr);
      if (found_str != NULL) 
      {
          sscanf(found_str + strlen(pRecStr), "%d", &value);
          printf("ForcedAlarmSwitch: %d\n", value);
          if(value == 1) force_alarm_flag = 1; 
					else force_alarm_flag = 0;
      }
      
      return true;  // 只要是有效JSON格式就返回成功
  }
  else 
  {
      return false;
  }
  //return false;
}


