#ifndef OS_CFG_H
#define OS_CFG_H

//GDT表大小，字节数
#define GDT_TABLE_SIZE 256
//GDT表第一项，代码段，选择子存放在CS寄存器中
#define KERNEL_SELECTOR_CS (1 * 8)
//GDT表第二项，数据段，选择子存放在DS寄存器中
#define KERNEL_SELECTOR_DS (2 * 8)

#define KERNEL_STACK_SIZE (8 * 1024)

//定义时钟10ms产生一次中断
#define OS_TICKS_MS 10
//空闲进程栈空间大小
#define IDLE_STACK_SIZE 1024

//操作系统版本号
#define OS_VERSION  "1.0.0"

#endif
