//存放操作系统内核使用的小工具库(字符串和内存方面)
#ifndef KLIB_H
#define KLIB_H

#include <stdarg.h>
#include "comm/types.h"

//字符串拷贝
void kernel_strcpy(char * dest, const char * src);
//字符串拷贝指定字节数
void kernel_strncpy(char * dest, const char * src, int size);
//字符串比较
int kernel_strncmp(const char * s1, const char * s2, int size);
//求字符串长度
int kernel_strlen(const char * str);


//内存拷贝
void kernel_memcpy(void * dest, void * src, int size);
//内存设置，目的地，数据，字节数s
void kernel_memset(void * dest, uint8_t v, int size);
//内存比较
int kernel_memcmp(void * d1, void * d2, int size);


//处理log_printf中传入参数问题
void kernel_vsprintf(char * buf, const char * fmt, va_list args);
//内核sprintf函数
void kernel_sprintf(char * buf, const char * fmt, ...);


#ifndef RELEASE
#define ASSERT(expr)    \
    if(!(expr)) pannic(__FILE__, __LINE__, __func__, #expr)
void pannic(const char * file, int line, const char * func, const char * cond);

#else
#define ASSERT(expr)    ((void)0)
#endif

#endif
