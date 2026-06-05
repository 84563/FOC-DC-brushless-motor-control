#include "int_key.h"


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


    // ----------------无刷电机霍尔跳变分流 ----------------
    else if (GPIO_Pin == GPIO_PIN_12 || GPIO_Pin == GPIO_PIN_13 || GPIO_Pin == GPIO_PIN_14)
    {
        if (machine_state == 1) // 必须是运行状态才换向
        {
            hall_count++; 
            current_hall_status = bldc_gethallstate(); // 调用你的获取函数
            
            if (current_hall_status != last_hall_status)
            {
                step_count++;
                if (step_count >= 12) {
                    hall_count_final = hall_count;
                    hall_count = 0;
                    step_count = 0;
                }
                last_hall_status = current_hall_status;

                // 核心：极速查表切管换向！
                if (current_hall_status > 0 && current_hall_status < 7) 
								{
                    if (machine_dir == 0) 
										{
											cw_bldc[current_hall_status - 1]();
                    }
										else
										{
											ccw_bldc[current_hall_status - 1]();
										}
                }
            }
        }
    }

}
