#include "stm32f10x.h"
#include "bsp_usart.h"
#include "bsp_systick.h"
#include "bsp_led.h"
#include "beep.h"
#include "timer.h"
#include "key.h"
#include "OLED.h"
#include "as608.h"
#include "rc522_config.h"
#include "rc522_function.h"
#include "core_delay.h"
#include "ultrasonic.h"
#include "bsp_esp8266_test.h"
#include "bsp_esp8266.h"
#include "adc.h"


extern bool flag_door;//门锁状态
extern u8 beep_flag, mqtt_flag, echo_received;//蜂鸣器		mqtt连接标志		回波接收标志
extern u16 g_key;
extern OperationState current_state;

uint8_t publish_flag =0;//发布任务标志
u16 g_value_AD;//ADC通道转换结果
int g_voltage_AO;//转换为模拟电压值
long g_force_val;//将模拟电压近似线性转换为压力值
bool force_alarm_flag = 0;//压力模块报警标志
u8 rc522_open_flag = 0, as608_open_flag = 0, key_open_flag = 0;//对应三种开锁方式
bool door_mode = 0, door_open_flag = 0, door_close_flag = 0;//判断门锁是否关闭
u16 door_time_cnt = 0;//统计门锁打开时间

void menu_title(void);
void menu_main(void);
void menu_unlock(void);
void menu_lock_manage(void);
void fsr_data_show_task(void);//压力传感器模块测试函数
void send_data_to_server(void);
void door_open_judge(void);
void door_close(void);
void door_open_perform(void);
void verify_double(char *message, char (*verificationFunction)(), uint8_t *secondaryFlag);
char press_FR_wrapper(void);

int main(void)
{
	flag_door = 0;
	force_alarm_flag = 0;
	
	SysTick_Init();//嘀嗒定时器初始化
	finger_usartx_init(57600);//
	//DEBUG_USARTx_Init(115200);//串口1调试
	CPU_TS_TmrInit();//内核计数器初始化
	tim2_init(9999, 7199);//1s  配置定时器
	key_init();	
	oled_init();
	tim4_init();//舵机的初始化
	rc522_init();
	hc_sr04_init();//超声波传感器初始化
	led_init();//低电平点亮
	pressure_sensor_init();//压力传感器模块初始化
	beep_init();//
	ESP8266_Init();//
	ESP8266_StaTcpClient_Unvarnish_ConfigTest();//连接云平台
	
	menu_title();
	Delay_ms(2000);
	menu_main();//
	while(PS_HandShake(&AS608Addr)){
		//printf("未识别到指纹模块r\n");
	}
	
	printf("开始测试\r\n");
	while (1)
	{
		press_FR();//指纹验证开锁
		rc522_handle();//RC522开锁
		Delay_us(50);
		fsr_data_show_task();//防拆报警模块
		Delay_us(50);
		handle_key_input();
		Delay_us(50);
		send_data_to_server();
		Delay_us(50);
		door_open_judge();
		Delay_us(50);
		door_close();
		Delay_us(50);
	}
}

void send_data_to_server(void){
	if(publish_flag == 1 && mqtt_flag == 1 )//发布任务时间到
    {
        ESP8266_SendDataTest();//发布数据
        publish_flag = 0;
    }
}


void door_open_judge(void) {
    // 基础模式：任意一种解锁方式都可以开门
    if (door_mode == 0) {
        if (rc522_open_flag || as608_open_flag || key_open_flag || flag_door) {
            door_open_perform();
        }
    }
    // 双重验证模式：需要两种特定方式组合才能开门
    else {
        // RFID卡验证通过，等待指纹验证
        if (rc522_open_flag) {
            verify_double("close finger", press_FR_wrapper, &rc522_open_flag);
        }
        // 指纹验证通过，等待RFID卡验证
        else if (as608_open_flag) {
            verify_double("close card", rc522_handle, &as608_open_flag);
        }
    }
}

// 执行开门动作的通用函数
void door_open_perform(void) {
    OLED_Clear();
    OLED_ShowString(0, 0, "door open", OLED_8X16);
    OLED_Update();
    
    TIM_SetCompare1(GENERAL_TIM, 1800);  // 旋转90度
    door_open_flag = 1;
    rc522_open_flag = 0;
    as608_open_flag = 0;
    key_open_flag = 0;
    flag_door = 0;  // 门锁状态用于上传云服务器
    
    Delay_ms(4000);  // 延时的目的是让屏幕一直显示开锁，同时等待关锁时间到
}

// press_FR函数的包装器，适配函数指针类型
char press_FR_wrapper(void) {
    press_FR();
    return as608_open_flag ? MI_OK : 0;
}

// 处理双重验证的通用函数
void verify_double(char *message, char (*verificationFunction)(), uint8_t *secondaryFlag) {
    while (1) {
        OLED_Clear();
        OLED_ShowString(0, 0, message, OLED_8X16);
        OLED_Update();
        
        // 执行对应的验证函数
        if (verificationFunction() == MI_OK) {
            door_open_perform();
            door_mode = 0;  // 完成双重验证后切换回基础模式
            break;
        }
        
        // 检测取消按键
        if (g_key == 34) {
            *secondaryFlag = 0;  // 提前退出需将该标志位置0
						door_mode = 0;  // 完成双重验证后切换回基础模式
            break;
        }
    }
}

void door_close(void){
	if(door_close_flag){
		OLED_Clear();
		OLED_ShowString(0, 0, "door close", OLED_8X16);
		OLED_Update();
		Delay_ms(2000);
		
		TIM_SetCompare1(GENERAL_TIM, 750);//归位
		door_close_flag = 0;
		door_open_flag = 0;
		menu_main();
	}
	
}

void menu_title(void){
	OLED_Clear();
	OLED_Printf(16, 16, OLED_8X16, "指纹识别电子"); //
	OLED_Printf(32, 32, OLED_8X16, "密码锁");
	OLED_Update();
}

void menu_main(void)
{
	OLED_Clear();
	OLED_ShowString(0, 0, "34:Unlock", OLED_8X16); //
	OLED_ShowString(0, 16, "14:Modify password", OLED_8X16);
	OLED_ShowString(0, 32, "24:Del fingerprint", OLED_8X16);
	OLED_ShowString(0, 48, "41:double unlock", OLED_8X16);
	OLED_Update();
}

void menu_unlock(void)
 {
	OLED_Clear();
	OLED_ShowString(0, 0, "Unlock:", OLED_8X16); //
	OLED_ShowString(0, 16, "1:Passcode", OLED_8X16);
	OLED_ShowString(0, 32, "2:Fingerprint", OLED_8X16);
	OLED_ShowString(0, 48, "3:RFID", OLED_8X16);
	OLED_Update();
}

void menu_lock_manage(void)
{
	OLED_Clear();
	
	OLED_ShowString(0, 0, "1:Modify password", OLED_8X16);
	OLED_ShowString(0, 16, "2:Add fingerprint", OLED_8X16);
	OLED_Update();
}

//压力传感器模块
void fsr_data_show_task(void){
	g_value_AD = T_Get_Adc_Average();//获取模拟电压0-4095
	g_voltage_AO = (float)g_value_AD / 4095 * 3300;//
	
	Delay_ms(1000);
	printf("AD值 = %d,电压值 = %d, 压力值 = %ld \r\n", g_value_AD, g_voltage_AO, g_force_val);

	if (g_voltage_AO < 1000)
	{    
		force_alarm_flag = 0;
		BEEP(0);
	}
	else
	{     
		BEEP(1);//假设低电平响
		force_alarm_flag = 1;//触发防拆报警
	}
}



