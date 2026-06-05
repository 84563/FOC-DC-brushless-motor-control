#include "bldc.h"
#include "tim.h"
#include "com_debug.h"




uint8_t machine_state = 0; //机器状态，0表示空闲，1表示运行
uint8_t machine_dir = 0; // 0:正转 1:反转
uint16_t global_duty = 0;

uint8_t current_hall_status = 0;
uint8_t last_hall_status = 0;

uint32_t hall_count = 0;
uint32_t hall_count_final = 0;
uint8_t step_count = 0;
uint16_t encoder_speed = 0;


//电机初始化
void bldc_init(void)
{
	//1.配置GPIOA5为输出，控制电机使能
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); 

	//3.启动PWM输出
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); //PA8
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2); //PA9		
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3); //PA10

	bldc_stop(); //初始状态为停机
}

//电机启动
void bldc_start(void)
{
	machine_state = 1;
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);

	current_hall_status = bldc_gethallstate();

	if(current_hall_status > 0 && current_hall_status < 7)
	{
		if(machine_dir == 0) //正转
		{
			cw_bldc[current_hall_status - 1](); //调用正转查表函数
		}
		else //反转
		{
			ccw_bldc[current_hall_status - 1](); //调用反转查表函数
		}
	}

}

//电机停止
void bldc_stop(void)
{

	machine_state = 0;
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0); //PA10

	// 清空测速标志位
    hall_count_final = 0;
    encoder_speed = 0;
}

//读取霍尔 (Ha:PB12, Hb:PB13, Hc:PB14)
uint8_t bldc_gethallstate(void)
{
	uint8_t hall_state = 0;

	if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12) == GPIO_PIN_SET)
	{
		hall_state |= 0x01; //Ha
	}
	if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET)
	{
		hall_state |= 0x02; //Hb
	}
	if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET)
	{
		hall_state |= 0x04; //Hc
	}

	return hall_state;
}

//DRV8313 专属 3-PWM 换向函数
void bldc_UH_VL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, global_duty); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0); //PA10
}
void bldc_UH_WL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, global_duty); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0); //PA10
}
void bldc_VH_WL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, global_duty); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0); //PA10
}
void bldc_VH_UL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, global_duty); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0); //PA10
}
void bldc_WH_UL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, global_duty); //PA10
}
void bldc_WH_VL(void)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0); //PA8
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0); //PA9
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, global_duty); //PA10
}


// 声明函数指针类型
typedef void (*BLDC_Ctr)(void);

// 正转查表指针数组
BLDC_Ctr cw_bldc[6] = {&bldc_WH_VL, &bldc_VH_UL, &bldc_WH_UL, &bldc_UH_WL, &bldc_UH_VL, &bldc_VH_WL};

// 反转查表指针数组
BLDC_Ctr ccw_bldc[6] = {&bldc_VH_WL,&bldc_UH_VL, &bldc_UH_WL, &bldc_WH_UL, &bldc_VH_UL, &bldc_WH_VL};



void bldc_setduty(uint16_t duty)
{
	if(duty > 0)
	{
		machine_dir = 0; //正转
		global_duty = (uint16_t)duty;
	}
	else
	{
		machine_dir = 1; //反转
		global_duty = (uint16_t)(-duty);
	}

	if(global_duty > 300) //安全限幅
	{
		global_duty = 300;
	}
}


// 拦截单片机系统滴答定时器，每 1ms 进一次这个函数
extern __IO uint32_t uwTick; 
static uint8_t systick_count = 0;

void HAL_IncTick(void)
{
    uwTick += 1; // 维持 HAL 库底层的时间跳动 (绝对不能删)

    // 如果电机正在运行，且已经捕获过完整的一圈霍尔数据
    if (machine_state == 1 && hall_count_final != 0)
    {
        systick_count++;
        // 切分出一个绝对精准的 50ms 周期
        if (systick_count >= 50) 
        {
            systick_count = 0;
            // 计算测速数值 (540000 是一圈12步状态下的工程系数)
            encoder_speed = (540000.0f / hall_count_final); 
        }
    }
}

