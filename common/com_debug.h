#ifndef __COM_DEBUG__
#define __COM_DEBUG__

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"
#include "string.h"

#define DEBUG_ENABLE

#ifdef DEBUG_ENABLE

#define file_name strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__
#define __file_name strrchr(file_name, '.') ? strrchr(file_name, '.') : file_name


#define debug_printf(format, ...) printf("[%s:%d] " format, __file_name, __LINE__, ##__VA_ARGS__)


#else
#define debug_printf(format, ...)
#endif



#endif 
