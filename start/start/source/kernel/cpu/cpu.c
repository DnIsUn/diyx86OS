/*
该文件放与cpu初始化相关的操作
包括配置gdt表，
*/
#include "cpu/cpu.h"
#include "os_cfg.h"
#include "comm/cpu_instr.h"
#include "cpu/irq.h"
#include "ipc/mutex.h"

//定义GDT表，就是segment_desc_t结构体数组
static segment_desc_t gdt_table[GDT_TABLE_SIZE];
//定义互斥锁
static mutex_t mutex;

//对GDT表中某项进行设置函数,selector表示相对于表基地址偏移的字节数
void segment_desc_set(int selector, uint32_t base, uint32_t limit, uint16_t attr)
{
    //通过表基地址+选择子来对表中某一项进行设置
    segment_desc_t * desc = gdt_table + selector / sizeof(segment_desc_t);

    //如果传入的limit值超过了20位limit可以表示的值的大小，通过设置G标志位来修改limit的单位为4kb(0x1000)
    if(limit > 0xFFFFF)
    {
        attr |= SEG_G;//将G设置为1
        limit /= 0x1000;
    }

    //开始对表中某项进行设置
    desc->limit15_0 = limit & 0xFFFF;
    desc->base15_0 = base & 0xffff;
    desc->base16_23 = (base >> 16) & 0xff;
    desc->attr = attr | (((limit >>16) & 0xf) << 8);
    desc->base31_24 = (base >> 24) & 0xff;
}

//在GDT表中申请一块空闲的项
int gdt_alloc_desc()
{
    //irq_state_t state = irq_enter_protection();
    mutex_lock(&mutex); //上锁
    for(int i = 1; i < GDT_TABLE_SIZE; i++)
    {
        segment_desc_t * desc = gdt_table + i;
        if(desc->attr == 0)
        {
            //irq_leave_protection(state);
            mutex_unlock(&mutex);//解锁
            return i * sizeof(segment_desc_t);
        }
    }
    //irq_leave_protection(state);
    mutex_unlock(&mutex);//解锁
    return -1;
}

//GDT表初始化函数
void init_gdt(void)
{
    //将表中所有结构体清零
    for(int i = 0; i < GDT_TABLE_SIZE; i++)
    {
        segment_desc_set(i * sizeof(segment_desc_t), 0, 0, 0);
    }
    //使用平坦模型，设置两个段，代码段和数据段，注意不能使用第0个表项，0-4GB
    segment_desc_set(KERNEL_SELECTOR_CS, 0, 0xFFFFFFFF, 
        SEG_P_PRESENT | SEG_DPL0 | SEG_S_NORMAL | SEG_TYPE_CODE | SEG_TYPE_RW | SEG_D);
    segment_desc_set(KERNEL_SELECTOR_DS, 0, 0xFFFFFFFF, 
        SEG_P_PRESENT | SEG_DPL0 | SEG_S_NORMAL | SEG_TYPE_DATA | SEG_TYPE_RW | SEG_D);

    //重新加载GDT表到GDTR寄存器，不再使用loader_16中定义的GDT表了，使用comm/cpu_instr.h中封装好的内联汇编代码加载
    lgdt((uint32_t)gdt_table, sizeof(gdt_table));
}



//CPU初始化函数
void cpu_init(void)
{
    mutex_init(&mutex);
    init_gdt();
}

//跳转到tss_sel任务
void switch_to_tss(int tss_sel)
{
    far_jump(tss_sel, 0);
}
