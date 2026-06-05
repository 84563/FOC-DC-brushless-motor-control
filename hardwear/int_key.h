#ifndef __INT_KEY_H
#define __INT_KEY_H

#include "main.h"
#include "com_debug.h"
#include "bldc.h"


extern uint8_t key_value; //外部变量，保存按键值



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);





#endif /* __INT_KEY_H */
