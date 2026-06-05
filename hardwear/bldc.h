#ifndef __BLDE_H
#define __BLDE_H

#include "main.h"





// ---------------- 暴露给全局的业务状态变量 ----------------
extern uint8_t machine_state;        // 0:停机 1:运行
extern uint8_t machine_dir;           // 0:正转 1:反转
extern uint16_t global_duty;        // 目标占空比 (当前最大安全限幅设置在300)
extern uint8_t current_hall_status; // 实时霍尔状态 (1~6)
extern uint16_t encoder_speed;      // 实时测算的转速

// ---------------- 暴露给外部中断(EXTI)使用的底层变量 ----------------
extern uint32_t hall_count;
extern uint32_t hall_count_final;
extern uint8_t step_count;
extern uint8_t last_hall_status;
extern void (*cw_bldc[6])(void);    // 正转查表指针
extern void (*ccw_bldc[6])(void);   // 反转查表指针



void bldc_init(void);

void bldc_start(void);

void bldc_stop(void);

uint8_t bldc_gethallstate(void);

void bldc_setduty(uint16_t duty);



#endif 
