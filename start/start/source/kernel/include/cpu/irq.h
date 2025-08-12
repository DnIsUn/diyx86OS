/*
存放中断文件有关的数据结构
*/
#ifndef IRQ_H
#define IRQ_H

#include "comm/types.h"

//定义中断号
#define IRQ0_DE             0
#define IRQ1_DB             1
#define IRQ2_NMI            2
#define IRQ3_BP             3
#define IRQ4_OF             4
#define IRQ5_BR             5
#define IRQ6_UD             6
#define IRQ7_NM             7
#define IRQ8_DF             8
#define IRQ10_TS            10
#define IRQ11_NP            11
#define IRQ12_SS            12
#define IRQ13_GP            13
#define IRQ14_PF            14
#define IRQ16_MF            16
#define IRQ17_AC            17
#define IRQ18_MC            18
#define IRQ19_XM            19
#define IRQ20_VE            20
#define IRQ21_CP            21
#define IRQ0_TIMER          0x20

//8259中断控制器芯片引脚定义
#define PIC0_ICW1           0x20
#define PIC0_ICW2           0x21
#define PIC0_ICW3           0x21
#define PIC0_ICW4           0x21
#define PIC0_IMR            0x21
#define PIC0_OCW2           0x20

#define PIC1_ICW1           0xA0
#define PIC1_ICW2           0xA1
#define PIC1_ICW3           0xA1
#define PIC1_ICW4           0xA1
#define PIC1_IMR            0xA1
#define PIC1_OCW2           0xA0

#define PIC_ICW1_ALWAYS_1   (1 << 4)
#define PIC_ICW1_ICW4       (1 << 0)
#define PIC_ICW4_8086       (1 << 0)

#define PIC_OCW2_EOI        (1 << 5)

#define IRQ0_PIC_START      0x20    //起始通道号

#pragma pack(1)

//定义IDT表中的结构体
typedef struct _gate_desc_t
{
    uint16_t offset15_0;
    uint16_t selector;
    uint16_t attr;
    uint16_t offset31_16;
}gate_desc_t;

#pragma pack()

//IDT表中attr属性标志位
#define GATE_P_PRESENT (1 << 15)    //
#define GATE_DPL0 (0 << 13)  //最高特权级0
#define GATE_DPL3 (3 << 13)  //最低特权级3
#define GATE_TYPE_INT (0xE << 8)

typedef struct _exception_frame_t 
{
    uint32_t gs, fs, es, ds;
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t num, err_code;
    uint32_t eip, cs, eflags; 
}exception_frame_t;

//将返回值为void,参数为void的函数定义为irq_handler_t
typedef void(*irq_handler_t)(void);

//对IDT表内某项进行设置函数
void gate_desc_set(gate_desc_t * desc, uint16_t selector, uint32_t offset, uint16_t attr);
//中断处理函数,需要用汇编写
void exception_handler_unknown(void);
//IDT表初始化函数
void irq_init(void);
//重新配置idt表
int irq_install(int irq_num, irq_handler_t handler);
/***********************start汇编中的中断处理函数***************************************/
//处理缺省异常
void exception_handler_unkonwn(void);
//除0异常
void exception_handler_divider(void);
void exception_handler_Debug (void);
void exception_handler_NMI (void);
void exception_handler_breakpoint (void);
void exception_handler_overflow (void);
void exception_handler_bound_range (void);
void exception_handler_invalid_opcode (void);
void exception_handler_device_unavailable (void);
void exception_handler_double_fault (void);
void exception_handler_invalid_tss (void);
void exception_handler_segment_not_present (void);
void exception_handler_stack_segment_fault (void);
void exception_handler_general_protection (void);
void exception_handler_page_fault (void);
void exception_handler_fpu_error (void);
void exception_handler_alignment_check (void);
void exception_handler_machine_check (void);
void exception_handler_smd_exception (void);
void exception_handler_virtual_exception (void);
void exception_handler_control_exception (void);

//关闭全局中断
void irq_disable_gloabal(void);
//开启全局中断
void irq_enable_global(void);
//8259芯片内部特定中断口的开启
void irq_enable(int irq_num);
//8259芯片内部特定中断口的关闭
void irq_disable(int irq_num);
//告诉8259中断控制器，中断中的内容已经处理完成了，后面再有中断就可以继续执行了
void pic_send_eoi(int irq_num);

typedef uint32_t irq_state_t;
//进入临界区,关中断，禁止切换进程
irq_state_t irq_enter_protection(void);
//退出临界区，开中断，允许切换经常
void irq_leave_protection(irq_state_t state);

#endif
