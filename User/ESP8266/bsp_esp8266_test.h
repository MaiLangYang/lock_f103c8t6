#ifndef  __BSP_ESP8266_TEST_H
#define	 __BSP_ESP8266_TEST_H

#include "stm32f10x.h"

/********************************** 用户需要设置的参数**********************************/
#define      macUser_ESP8266_ApSsid                       "realme"         //要连接的热点的名称
#define      macUser_ESP8266_ApPwd                        "ys211629969"           //要连接的热点的密钥


#define MQTT_BROKERADDRESS "ivsoTj7aI3k.iot-as-mqtt.cn-shanghai.aliyuncs.com"   //服务器域名

#define MQTT_CLIENT_ID  "Lock|securemode=2\\,signmethod=hmacsha1\\,timestamp=1751261285516|"  //客户编号
#define MQTT_USER_NAME  "Lock&ivsoTj7aI3k"                                //用户名
#define MQTT_PASSWD     "038B3EC47A54724D34949ED0855729B938025F51"              //用户密码
#define MQTT_SUBSCRIBE_TOPIC  "/sys/ivsoTj7aI3k/Lock/thing/service/property/set"    //订阅主题
#define MQTT_PUBLISH_TOPIC    "/sys/ivsoTj7aI3k/Lock/thing/event/property/post"     //消息发布

/********************************** 外部全局变量 ***************************************/
extern volatile uint8_t ucTcpClosedFlag;


/********************************** 测试函数声明 ***************************************/
void ESP8266_StaTcpClient_Unvarnish_ConfigTest(void);
void ESP8266_SendDataTest(void);

#endif /* __BSP_ESP8266_TEST_H */

