/*
存放CPU有关的数据结构
*/
#ifndef CPU_H
#define CPU_H

#include "comm/types.h"

#define EFLAGS_DEFAULT  (1 << 1)
#define EFLAGS_IF       (1 << 9)

#pragma pack(1)

//定义GDT表中的段描述符结构体
typedef struct _segment_desc_t
{
    uint16_t limit15_0;
    uint16_t base15_0;
    uint8_t base16_23;
    uint16_t attr;
    uint8_t base31_24;
}segment_desc_t;

//定义任务状态段(TSS)，在进行进程切换时，记录当前进程的状态
typedef struct _tss_t
{
    uint32_t pre_link; //前一个任务的连接
    uint32_t esp0, ss0, esp1, ss1, esp2, ss2;
    uint32_t cr3;
    uint32_t eip, eflags, eax, ecx, edx, ebx, esp, ebp, esi, edi; //通用寄存器
    uint32_t es, cs, ss, ds, fs, gs; //段寄存器
    uint32_t ldt;
    uint32_t iomap;
}tss_t;


#pragma pack()

//GDT表中attr属性标志位置1
#define SEG_G (1 << 15) //G limit单位
#define SEG_D (1 << 14) //D/B 32位
#define SEG_P_PRESENT (1 << 7)  //P这个段是否存在
#define SEG_DPL0 (0 << 5)   //DPL最高特权级
#define SEG_DPL3 (3 << 5)   //DPL最低特权级
#define SEG_S_SYSTERM (0 << 4)  //S这个段是系统段
#define SEG_S_NORMAL (1 << 4)   //S这个段是普通的代码数据段
#define SEG_TYPE_CODE (1 << 3)  //这个段是代码段
#define SEG_TYPE_DATA (0 << 3)  //这个段是数据段
#define SEG_TYPE_RW (1 << 1)    //这个段是可读写的
#define SEG_TYPE_TSS (9 << 0) //指向的是tss

//对GDT表内某项进行设置函数
void segment_desc_set(int selector, uint32_t base, uint32_t limit, uint16_t attr);

//CPU初始化函数
void cpu_init(void);

//在GDT表中申请一块空闲的项
int gdt_alloc_desc();

//跳转到tss_sel任务
void switch_to_tss(int tss_sel);


#endif
