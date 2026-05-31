#include "app_key.h"



uint8_t key_value = 0; //全局变量，保存按键值
extern uint8_t page_flag; //外部变量，表示当前页面标志
extern uint8_t machine_id; //外部变量，表示当前机器ID
extern uint8_t machine_state; //外部变量，表示当前机器状态
extern int16_t set_nums; //外部变量，表示设定速度数值

//按键处理函数
void app_key_process(void)
{
	if(key_value == 0)return;
   if(key_value == 4)
   {
        //当按下KEY4时，切换页面
        page_flag = (page_flag + 1) % 2; 
        key_value = 0; //重置按键值
        OLED_Clear();//清屏
   }
   if(page_flag == 1)
   {
        //idle页面，显示机器状态和ID
        if(key_value == 2)
        {
            machine_id++; //按下KEY2时，增加机器ID
            if(machine_id > 99)machine_id = 99; //限制机器ID最大值
            key_value = 0; //重置按键值   
        }
        if(key_value == 3)
        {
            machine_id--; //按下KEY3时，减少机器ID
            if(machine_id < 1)machine_id = 1; //限制机器ID最小值
            key_value = 0; //重置按键值   
        }
   }
   else
   {
        //速度页面，显示当前速度
        if(key_value == 1)
        {
            //启动或者停止电机
            if(machine_state == 0)
            {
                //电机启动函数
                machine_state = 1; //更新机器状态为运行
            }
            else 
            {
                //电机停止函数
                machine_state = 0; //更新机器状态为空闲
            }
						key_value = 0;
        }
        if(key_value == 2)
        {
            set_nums += 50;//按下KEY2时，增加设定速度
            if(set_nums > 600)set_nums = 600; //限制设定速度最大值
            key_value = 0; //重置按键值   
        }
        if(key_value == 3)
        {
            set_nums -= 50;//按下KEY3时，减少设定速度
            if(set_nums < -600)set_nums = -600; //限制设定速度最小值
            key_value = 0; //重置按键值   
        }
   }
}

//外部中断回调函数
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    //判断是哪个按键的外部中断
    if (GPIO_Pin == key1_Pin || GPIO_Pin == key2_Pin || GPIO_Pin == key3_Pin || GPIO_Pin == key4_Pin)
    {
//        HAL_Delay(10); //消抖延时

        if (HAL_GPIO_ReadPin(key1_GPIO_Port, key1_Pin) == GPIO_PIN_RESET) //判断按键是否按下
        {
						debug_printf("KEY1 \r\n");
            key_value = 1; //设置按键值
        }
        else if (HAL_GPIO_ReadPin(key2_GPIO_Port, key2_Pin) == GPIO_PIN_RESET)
        {
            debug_printf("KEY2 \r\n");
            key_value = 2; //设置按键值
        }
        else if (HAL_GPIO_ReadPin(key3_GPIO_Port, key3_Pin) == GPIO_PIN_RESET)
        {
            debug_printf("KEY3 \r\n");
            key_value = 3; //设置按键值
        }
        else if (HAL_GPIO_ReadPin(key4_GPIO_Port, key4_Pin) == GPIO_PIN_RESET)
        {
            debug_printf("KEY4 \r\n");
            key_value = 4; //设置按键值
        }
    }
}
