#include "tools/klib.h"
#include "tools/log.h"
#include "comm/cpu_instr.h"

//字符串拷贝
void kernel_strcpy(char * dest, const char * src)
{
    if(!dest || !src)//其中一个为空
    {
        return;
    }
    while(*dest && *src)
    {
        *dest++ = *src++;
    }
    *dest = '\0';
}
//字符串拷贝指定字节数
void kernel_strncp(char * dest, const char * src, int size)
{
    if(!dest || !src)
    {
        return;
    }
    char * d = dest;
    const char * s = src;
    while((size-- >0) && (*s))//size>0且源字符串没结束
    {
        *d++ = *s++;
    }
    if(size == 0)
    {
        *(d - 1) = '\0';
    }
    else//源字符串结束
    {
        *d = '\0';
    }
}
//字符串比较,s1=abc,s2=abcdef也认为是相等，一样返回0，不一样返回1
int kernel_strncmp(const char * s1, const char * s2, int size)
{
    if(!s1 || !s2)
    {
        return -1;
    }
    while(*s1 && *s2 && (*s1 == *s2) && size)
    {
        s1++;
        s2++;
    }
    return !((*s1 == '\0') || (*s2 == '\0') || (*s1 == *s2));
}
//求字符串长度，不包括'\0'
int kernel_strlen(const char * str)
{
    if(!str)
    {
        return 0;
    }    

    const char * c = str;
    int len = 0;
    while(*c++)
    {
        len++;
    }
    return len;
}


//内存拷贝
void kernel_memcpy(void * dest, void * src, int size)
{
    if(!dest || !src || !size)
    {
        return;
    }

    uint8_t * s = (uint8_t *)src;
    uint8_t * d = (uint8_t *)dest;
    while(size--)
    {
        *d++ = *s++;
    }
}
//内存设置，目的地，数据，字节数s
void kernel_memset(void * dest, uint8_t v, int size)
{
    if(!dest || !size)
    {
        return;
    }

    uint8_t * d = (uint8_t *)dest;
    while(size--)
    {
        *d++ =v;
    }
}
//内存比较，一样返回0，不一样返回1
int kernel_memcmp(void * d1, void * d2, int size)
{
    if(!d1 || !d2 || !size)
    {
        return 1;
    }

    uint8_t * p_d1 = (uint8_t *)d1;
    uint8_t * p_d2 = (uint8_t *)d2;
    while(size--)
    {
        if(*p_d1++ != *p_d2++)
        {
            return 1;
        }
    }
    return 0;
}


//将数字转化为字符串（目的地， 数字， 进制）
void kernel_itoa(char * buf, int num, int base)
{
    static const char * num2ch = {"FEDCBA9876543210123456789ABCDEF"};
    char * p = buf;
    int old_num = num;

    if((base != 2) && (base != 8) && (base != 10) && (base != 16))
    {
        *p = '\0';
        return;
    }

    if((num < 0) && (base == 10))
    {
        *p++ = '-';
    }

    do
    {
        char ch = num2ch[num % base + 15];
        *p++ = ch;
        num /= base;
    }while(num);

    *p-- = '\0';

    char * start = (old_num > 0) ? buf : buf + 1;
    while(start < p)
    {
        char ch = *start;
        *start = *p;
        *p = ch;

        p--;
        start++;
    }

}


//处理log_printf中传入参数问题
void kernel_vsprintf(char * buf, const char * fmt, va_list args)
{
    enum {NORMAL, READ_FMT} state = NORMAL; //定义一个有NORMAL, READ_FMT两种状态的状态机state，初始状态为Normal
    char * curr = buf;
    char ch;
    while((ch = *fmt++))
    {
        switch (state)
        {
            case NORMAL:
                if(ch == '%')
                {
                    state = READ_FMT;
                }
                else
                {
                    *curr++ = ch;
                }
                break;
            case READ_FMT:
                if(ch == 'd')
                {
                    int num = va_arg(args, int);
                    kernel_itoa(curr, num, 10);
                    curr += kernel_strlen(curr);
                }
                else if(ch == 's')
                {
                    const char * str = va_arg(args, char *);
                    int len = kernel_strlen(str);
                    while(len--)
                    {
                        *curr++ = *str++;
                    }
                }
                else if(ch == 'x')
                {
                    int num = va_arg(args, int);
                    kernel_itoa(curr, num, 16);
                    curr += kernel_strlen(curr);
                }
                else if(ch == 'c')
                {
                    char c = va_arg(args, int);
                    *curr++ = c;
                }
                state = NORMAL;
                break;
        }
    }
}

//内核sprintf函数
void kernel_sprintf(char * buf, const char * fmt, ...)
{
    va_list args;
    //将...可变参数存储到arg中
    va_start(args, fmt);
    //生成最终的字符串并保存在buf中
    kernel_vsprintf(buf, fmt, args);
    //释放args资源
    va_end(args);
}

void pannic (const char * file, int line, const char * func, const char * cond) {
    log_printf("assert failed! %s", cond);
    log_printf("file: %s\nline %d\nfunc: %s\n", file, line, func);

    for (;;) {
        hlt();
    }
}

