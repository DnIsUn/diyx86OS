#include <stdarg.h>
#include "tools/log.h"
#include "comm/cpu_instr.h"
#include "tools/klib.h"
#include "cpu/irq.h"
#include "ipc/mutex.h"

static mutex_t mutex;


#define COM1_PORT           0x3F8       // RS232串行端口0（主机上接屏幕的那个口）

//日志初始化
void log_init(void)
{
    mutex_init(&mutex);
    outb(COM1_PORT + 1, 0x00);   //关闭串行口中断 
    outb(COM1_PORT + 3, 0x80);    
    outb(COM1_PORT + 0, 0x03);    
    outb(COM1_PORT + 1, 0x00);    
    outb(COM1_PORT + 3, 0x03);    
    outb(COM1_PORT + 2, 0xC7);    
    outb(COM1_PORT + 4, 0x0F);
}

//日志输出接口函数
void log_printf(const char * fmt, ...)
{

    char str_buf[128];
    va_list args;
    //数组清零
    kernel_memset(str_buf, '\0', sizeof(str_buf));
    //将...可变参数存储到arg中
    va_start(args, fmt);
    //生成最终的字符串并保存在str_buf中
    kernel_vsprintf(str_buf, fmt, args);
    //释放args资源
    va_end(args);

    //irq_state_t state = irq_enter_protection();//进入临界区
    mutex_lock(&mutex);
    const char * p = str_buf;
    while(*p != '\0')
    {
        while((inb(COM1_PORT + 5) & (1 << 6)) == 0);    //对串行接口进行忙检测
                                                                              outb(COM1_PORT, *p++);
    }

    outb(COM1_PORT, '\r');
    outb(COM1_PORT, '\n');
    //irq_leave_protection(state); //退出临界区
    mutex_unlock(&mutex);
}
