#include "key.h"
#include "OLED.h"
#include "./dwt_delay/core_delay.h"
#include "timer.h"
#include "as608.h"
#include "rc522_function.h"
#include "beep.h"

//中断方式实现按键检测

//Mod(修改密码和添加指纹)   Del(删除指纹)    OK    An(安全模式)      *(删除一位)   	OF(密码输入按键和回退主菜单)
//14                        24               43    41                 44             34

u16 g_key = 111, password_length_entered = 0;//按键默认值		已输入密码长度
u16 tmpPassword[passwordSize] = {0};//用于修改密码时二次验证
u16 inputPassword[passwordSize] = {0};//输入密码
u16 correctPassword[passwordSize] = {0};//设置默认密码四个0
u16 flag_modpassword;//是否处于修改密码状态			1-确认原密码		2-输入新密码	3-二次输入校验新密码
OperationState current_state = STATE_NORMAL;		// 全局状态变量
u8 beep_flag = 0,  waitTimeFlag = 0, numOfError = 0;//蜂鸣器标志位				锁定计时标志位	按键开锁错误次数
bool lockCountFlag = 0;//开锁失败报警标志位

extern u8 key_open_flag;
extern bool door_mode;

extern void menu_lock_manage(void);
extern void menu_unlock(void);
extern void menu_main(void);
	
// 初始化GPIO
static void KEY_GPIO_Config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;

  // 使能GPIOA时钟
  RCC_APB2PeriphClockCmd(ROW_GPIO_CLK, ENABLE);

  // 配置行引脚为输出模式
  GPIO_InitStructure.GPIO_Pin = ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(ROW_GPIO_PORT, &GPIO_InitStructure);

  // 配置列引脚为输入上拉模式
  GPIO_InitStructure.GPIO_Pin = COL_PIN_0 | COL_PIN_1 | COL_PIN_2 | COL_PIN_3;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_Init(COL_GPIO_PORT, &GPIO_InitStructure);
}


// 外部中断初始化
static void EXTIX_Init(void)
{
  EXTI_InitTypeDef EXTI_InitStructure;
  NVICx_Init();

  // 使能复用时钟
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

  // 将列引脚连接到外部中断线
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource3);

  // 配置EXTI_Line
  EXTI_InitStructure.EXTI_Line = EXTI_Line0 | EXTI_Line1 | EXTI_Line2 | EXTI_Line3;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;//下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);
}

//按键初始化
void key_init(void)
{
  KEY_GPIO_Config();
  EXTIX_Init();
}

//中断优先级配置（这里添加的优先级不清楚有什么作用）
static void NVICx_Init(void)
{
  NVIC_InitTypeDef   NVIC_InitStructure;

  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2

  NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;//外部中断0
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级2
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;//子优先级2
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//中断通道使能
  NVIC_Init(&NVIC_InitStructure);

  NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;//外部中断1
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级2
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;//子优先级2
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//中断通道使能
  NVIC_Init(&NVIC_InitStructure);

  NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;//外部中断2
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级2
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;//子优先级2
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//中断通道使能
  NVIC_Init(&NVIC_InitStructure);

  NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;//外部中断3
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级2
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;//子优先级2
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//中断通道使能
  NVIC_Init(&NVIC_InitStructure);
}


//关闭外部中断pF1~4
void EXTIX0_3_disable(void)
{
  EXTI_InitTypeDef   EXTI_InitStructure;

  /* 配置EXTI_Line0,1,2,3 */
  EXTI_InitStructure.EXTI_Line = EXTI_Line1 | EXTI_Line2 | EXTI_Line3 | EXTI_Line0;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = DISABLE;//中断线失能
  EXTI_Init(&EXTI_InitStructure);//配置
}

//开启外部中断pb1~4
void EXTIX0_3_enable(void)
{
  EXTI_InitTypeDef   EXTI_InitStructure;

  /* 配置EXTI_Line0,1,2,3 */
  EXTI_InitStructure.EXTI_Line = EXTI_Line1 | EXTI_Line2 | EXTI_Line3 | EXTI_Line0;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;//中断线使能
  EXTI_Init(&EXTI_InitStructure);//配置
}



// 处理按键输入
void handle_key_input(void)
{
	//printf("current_state:%d\r\n",current_state);
  switch (current_state)
  {
    case STATE_NORMAL:
      if (g_key == 34)   // 执行解锁菜单
      {
        menu_unlock();
				g_key = 111;
        current_state = STATE_UNLOCK_MENU;
        //waitEnter();
      }
      else if (g_key == 14)     // 执行密码修改和指纹添加菜单
      {
        menu_lock_manage();
				g_key = 111;
				current_state = STATE_MOD_PASSWORD;
				
      }
      else if (g_key == 24)     // 删除指纹
      {       
				//可以添加删除前的密码验证
				g_key = 111;
				Del_FR();
				current_state = STATE_NORMAL;
				menu_main();
      }
      else if (g_key == 41)     // 进入安全模式
      {
				g_key = 111;
        // 安全模式操作
				door_mode = 1;
				OLED_Clear();
				OLED_ShowString(0, 0, "safety mode", OLED_8X16);
				OLED_Update();
      }

      break;

    case STATE_UNLOCK_MENU:
			//printf("STATE_UNLOCK_MENU g_key value: %d\n", g_key);			
      switch (g_key)
      {
        case 1: // 密码解锁
          g_key = 111;
          current_state = STATE_INPUT_PASSWORD;
          OLED_Clear();
          OLED_ShowString(0, 0, "enter passcode:", OLED_8X16);
					OLED_ShowString(0, 16, "                ", OLED_8X16);
					OLED_ShowString(0, 32, "                ", OLED_8X16);//让密码都显示在第三行
          OLED_Update();
          break;

        case 2: // 指纹解锁
          g_key = 111;
					OLED_Clear();
					OLED_ShowString(0, 0, "close finger", OLED_8X16);
					OLED_Update();
					press_FR();//指纹验证
          break;

        case 3: // RFID解锁
          g_key = 111;
					OLED_Clear();
					OLED_ShowString(0, 0, "close card", OLED_8X16);					
          OLED_Update();
				
					char tmpStatus = 0;
					while(1){
						tmpStatus = rc522_handle();
						if (tmpStatus==MI_OK)	break;
					}
					
          break;

        case 34://回到主菜单
          g_key = 111;
          current_state = STATE_NORMAL;
					menu_main();
          break;
      }

      break;

    case STATE_INPUT_PASSWORD:
			if(g_key == 34){
				g_key = 111;
				current_state = STATE_NORMAL;
				menu_main();
			}
			//printf("enter password_length_entered: %d\n", password_length_entered);
		
      if (g_key == 44)   // 清除一位
      {
        if (password_length_entered % passwordSize >= 0)
        {
          for (int i = passwordSize - 2; i >= 0; i--)   // 元素后移
          {
            inputPassword[i + 1] = inputPassword[i];
          }					
          inputPassword[0] = 0;
					OLED_ShowString(0 + (password_length_entered - 1) * 16, 32, "  ",OLED_8X16);
					OLED_UpdateArea(0 + (password_length_entered - 1) * 16, 32, 32, 16);//
					//printf("del password_length_entered: %d\r\n", password_length_entered);
					password_length_entered--; // 长度减一
        }
				g_key = 111;
      }
      else if (g_key < 10)     // 输入数字
      {				
        //printf("enter password_length_entered input\n");
				for (int i = 0; i < passwordSize - 1; i++)   // 元素前移
        {
          inputPassword[i] = inputPassword[i + 1];
        }
        password_length_entered %= 4;				
        inputPassword[passwordSize - 1] = g_key;
				OLED_ShowNum(0 + password_length_entered * 16, 32, g_key, 1, OLED_8X16);
				OLED_UpdateArea(0, 32, 128, 16);
				
        password_length_entered++;
				g_key = 111;
      }
      else if (g_key == 43)     // 确认
      {
				g_key = 111;
				
				//密码修改				
        if(flag_modpassword == 1 && checkPasscode()){//确认原密码
					//current_state = STATE_MOD_PASSWORD;
					
					flag_modpassword = 2;
					printf("flag_modpassword: %d\n", flag_modpassword);
					
					OLED_Clear();
					OLED_ShowString(0, 0, "enter correct,",OLED_8X16);
					OLED_ShowString(0, 16, "enter new pw:",OLED_8X16);					
					OLED_ShowString(0, 32, "               ", OLED_8X16);
					OLED_Update();
					
					break;
				}
				
				if(flag_modpassword == 2){//输入新密码
					flag_modpassword = 3;
					
					for(int i = 0; i < passwordSize; i++){
						tmpPassword[i] = inputPassword[i];
					}
					
					OLED_Clear();
					OLED_ShowString(0, 0, "enter new passw-",OLED_8X16);
					OLED_ShowString(0, 16, "ord again:",OLED_8X16);					
					OLED_ShowString(0, 32, "               ", OLED_8X16);
					OLED_Update();
					//
					break;
				}
				
				if(flag_modpassword == 3){//再次输入，判断两次输入新密码是否一致
					
					u8 shouldBreakCase = 0; //用于跳出本次输入
					
					for(int i = 0;i < passwordSize; i++){
						if(tmpPassword[i] != inputPassword[i]){
							OLED_Clear();
							OLED_ShowString(0, 0, "enter error ple-",OLED_8X16);
							OLED_ShowString(0, 16, "ase enter again:",OLED_8X16);					
							OLED_ShowString(0, 32, "               ", OLED_8X16);
							OLED_Update();
							
							flag_modpassword = 3;
							current_state = STATE_INPUT_PASSWORD;
							shouldBreakCase = 1;
							break;//先跳出for循环
						}
					}
					
					if(shouldBreakCase == 1){
						break;//跳出case 
					}
					
					for(int i = 0;i < passwordSize; i++){//修改密码
						correctPassword[i] = inputPassword[i];
						//printf("inputPassword:%d\r\n",inputPassword[i]);
						//printf("correctPassword:%d\r\n",correctPassword[i]);
					}
					
					flag_modpassword = 0;
										
					OLED_Clear();
					OLED_ShowString(0, 0, "successfully mod",OLED_8X16);			
					OLED_Update();
					Delay_ms(2000);
					
					current_state = STATE_NORMAL;//验证完成后回到正常状态
					menu_main();
					break;
				}
				
				//开锁验证
				if(flag_modpassword == 0 && checkPasscode()) {//开锁验证 密码正确
					key_open_flag = 1;
					
					OLED_Clear();
					OLED_ShowString(0, 0, "password correct", OLED_8X16);				
					OLED_Update();
					Delay_ms(1000);
					
					current_state = STATE_NORMAL; // 验证完成后回到正常状态					
				}
				else if(flag_modpassword == 0 && !checkPasscode()){//开锁验证密码错误
					OLED_Clear();
					OLED_ShowString(0, 0, "password error", OLED_8X16);
					OLED_Update();				
					Delay_ms(1000);
					
					numOfError++;
					//printf("numOfError=%d\r\n", numOfError);
					
					//如果按键开锁错误三次以上，锁定键盘1分钟
					if(numOfError >= 3){		
						lockCountFlag = 1;//开锁报警标志，在上传云平台后置零
						BEEP(1);
						showWaitTime();
						BEEP(0);
						numOfError = 0;						
					}
					printf("lockCountFlag=%d\r\n", lockCountFlag);
					current_state = STATE_UNLOCK_MENU; // 验证完成后回到正常状态					
					menu_unlock();
				} 				
      }
			
      break;
			
		case STATE_MOD_PASSWORD:
			if(g_key == 34){
				current_state = STATE_NORMAL;
				menu_main();
			}
		
			if(g_key == 1){//修改密码				
				flag_modpassword = 1;//密码修改标志
				//printf("flag_modpassword: %d\n", flag_modpassword);
				
				OLED_Clear();
				OLED_ShowString(0, 0, "enter original ",OLED_8X16);
				OLED_ShowString(0, 16, "passward:",OLED_8X16);					
				OLED_ShowString(0, 32, "               ", OLED_8X16);
				OLED_Update();
				
				g_key = 111;
				current_state = STATE_INPUT_PASSWORD;//切换到密码输入状态
			}
			else if(g_key == 2){//添加指纹
				Add_FR();
				g_key = 111;
				Delay_ms(1000);
				menu_main();//回到主界面
				current_state = STATE_NORMAL;//切换到
			}
			break;
  }
}

void showWaitTime(void){
	//printf("enter showWaitTime\r\n");
	OLED_Clear();
	OLED_ShowString(0, 0, "wait 1 minute", OLED_8X16);
	OLED_Update();
	
	TIM_Cmd(TIM2, ENABLE);
	//printf("before waitTimeFlag=%d\r\n", waitTimeFlag);
	while(!waitTimeFlag);//
	//printf("after waitTimeFlag=%d\r\n", waitTimeFlag);
	waitTimeFlag = 0;
}


//密码验证
bool checkPasscode(void)
{
  u8 i;

  if (password_length_entered == passwordSize)
  {
    for (i=0; i<passwordSize; i++)
    {
			//printf("inputPassword:%d\r\n",inputPassword[i]);
			//printf("correctPassword:%d\r\n",correctPassword[i]);
      if (inputPassword[i] != correctPassword[i])
      {
        return false;            
      }
    }
	return true;		
  }
  return false;
	//printf("password_length_entered:%d\r\n",password_length_entered);
}




#if 0
// 定义按键值
char keys[4][4] =
{
  {'A', '3', '2', '1'},
  {'B', '6', '5', '4'},
  {'C', '9', '8', '7'},
  {'F', 'E', '0', 'D'}
};

//轮询方式扫描
char read_key(void)
{
  uint8_t row, col;

  for (row = 0; row < 4; row++)
  {
    // 设置所有行引脚为高电平
    GPIO_SetBits(ROW_GPIO_PORT, ROW_PIN_0 | ROW_PIN_1 | ROW_PIN_2 | ROW_PIN_3);

    // 将当前行引脚设置为低电平
    switch (row)
    {
      case 0:
        GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_0);
        break;

      case 1:
        GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_1);
        break;

      case 2:
        GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_2);
        break;

      case 3:
        GPIO_ResetBits(ROW_GPIO_PORT, ROW_PIN_3);
        break;
    }

    // 读取列引脚状态
    for (col = 0; col < 4; col++)
    {
      if (GPIO_ReadInputDataBit(COL_GPIO_PORT, (1 << col)) == 0)
      {
        //delay_ms(20); // 消抖
        SysTick_Delay_ms(20);

        if (GPIO_ReadInputDataBit(COL_GPIO_PORT, (1 << col)) == 0)
        {
          // 等待按键释放
          while (GPIO_ReadInputDataBit(COL_GPIO_PORT, (1 << col)) == 0);

          printf("Pressed g_key: %c\n", keys[row][col]);

          return keys[row][col];

        }
      }
    }
  }

  return '\0';
}
#endif

