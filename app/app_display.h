#ifndef __KEY_DISPLAY_H
#define __KEY_DISPLAY_H 

#include "OLED.h"
#include "com_debug.h"




extern uint8_t machine_state;      // 0:停机 1:运行





void app_display_show(void);
void app_display_init(void);




#endif /* __KEY_DISPLAY_H */
