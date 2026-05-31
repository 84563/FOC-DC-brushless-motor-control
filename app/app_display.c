#include "app_display.h"


/**
 * 展示页面0：
 * 第一行：牛战士电机项目
 * 第二行：设置的速度
 * 第三行：编码器读取的速度
 * 展示页面1：
 * 第一行：机器ID
 * 第二行：机器状态
 */

uint8_t page_flag = 0; //页面标志，0表示速度页面，1表示状态页面
uint8_t machine_id = 1; //机器ID，初始值为1
uint8_t machine_state = 0; //机器状态，0表示空闲，1表示运行
int16_t set_nums = 0; //设定速度数值，初始值为0
int16_t enc_speed = 0; //编码器读取的速度，初始值为0

void app_display_show(void)
{
    if(page_flag == 1)
    {
        //页面1显示机器状态和ID
        OLED_ShowString(0, 0, "Machine ID:", OLED_8X16);
        OLED_ShowNum(96, 0, machine_id, 2, OLED_8X16); //显示机器ID，长度为2位
        OLED_ShowString(0, 16, "State:", OLED_8X16);
        if(machine_state == 0)
        {
            OLED_ShowString(48, 16, "Idle", OLED_8X16); //显示空闲状态
        }
        else 
        {
            OLED_ShowString(48, 16, "Running", OLED_8X16); //显示运行状态
        }
    }

    else
    {
        //1.显示标题
				OLED_ShowString(0, 0, "BLDC Project", OLED_8X16);
        
        //2.显示设定速度
        OLED_ShowString(0, 16, "Set Speed:", OLED_8X16);
        //判断速度的正负号
        if(set_nums >= 0)
        {
            OLED_ShowChar(88, 16, '+', OLED_8X16); //显示正号
            OLED_ShowNum(96, 16, set_nums, 4, OLED_8X16); //显示设定速度，长度为4位
        }
        else 
        {
            OLED_ShowChar(88, 16, '-', OLED_8X16); //显示负号
            OLED_ShowNum(96, 16, -set_nums, 4, OLED_8X16); //显示设定速度，长度为4位
        }

        //3.显示编码器读取的速度
        OLED_ShowString(0, 32, "Enc Speed:", OLED_8X16);
        OLED_ShowNum(96, 32, enc_speed, 4, OLED_8X16); 
    }   
    //5.更新显示
    OLED_Update();
}


//显示初始化函数
void app_display_init(void)
{
   OLED_Init(); //初始化OLED显示
}


