/*
该文件放与中断和异常相关的函数
包括配置IDT表，
*/
#include "cpu/irq.h"
#include "cpu/cpu.h"
#include "comm/cpu_instr.h"
#include "os_cfg.h"
#include "tools/log.h"

//IDT表的大小，也就是能够处理异常的个数
#define IDT_TABLE_NR 128
//定义IDT表，就是gate_desc_t类型结构体数组
static gate_desc_t idt_table[IDT_TABLE_NR];


//打印内核寄存器信息
static void dump_core_regs(exception_frame_t * frame)
{
    log_printf("IRQ: %d, error code: %d", frame->num, frame->err_code);
    log_printf("CS: %d\r\nDS: %d\r\nES: %d\r\nSS: %d\r\nFS:%d\r\nGS:%d",
        frame->cs, frame->ds, frame->es, frame->ds, frame->fs, frame->gs);
    log_printf("EAX:0x%x\r\n"
                "EBX:0x%x\r\n"
                "ECX:0x%x\r\n"
                "EDX:0x%x\r\n"
                "EDI:0x%x\r\n"
                "ESI:0x%x\r\n"
                "EBP:0x%x\r\n"
                "ESP:0x%x\r\n",
               frame->eax, frame->ebx, frame->ecx, frame->edx,
               frame->edi, frame->esi, frame->ebp, frame->esp);
    log_printf("EIP:0x%x\r\nEFLAGS:0x%x\r\n", frame->eip, frame->eflags);
}

//中断默认处理---死机
static void do_default_handler(exception_frame_t * frame, char * meg)
{
    log_printf("---------------------------------------");
    log_printf("IRQ/Exception happend: %s", meg);
    dump_core_regs(frame);
    for(;;) {
        hlt();  //cpu暂停运行 内联汇编
    }
}

/*************************************中断/异常处理函数************************************************* */
//处理缺省异常
void do_handler_unknown(exception_frame_t * frame)
{
    do_default_handler(frame, "unkonwn exception");
}
//除0异常
void do_handler_divider(exception_frame_t * frame)
{
    do_default_handler(frame, "dvider exception");
}
void do_handler_Debug(exception_frame_t * frame) {
	do_default_handler(frame, "Debug Exception");
}

void do_handler_NMI(exception_frame_t * frame) {
	do_default_handler(frame, "NMI Interrupt.");
}

void do_handler_breakpoint(exception_frame_t * frame) {
	do_default_handler(frame, "Breakpoint.");
}

void do_handler_overflow(exception_frame_t * frame) {
	do_default_handler(frame, "Overflow.");
}

void do_handler_bound_range(exception_frame_t * frame) {
	do_default_handler(frame, "BOUND Range Exceeded.");
}

void do_handler_invalid_opcode(exception_frame_t * frame) {
	do_default_handler(frame, "Invalid Opcode.");
}

void do_handler_device_unavailable(exception_frame_t * frame) {
	do_default_handler(frame, "Device Not Available.");
}

void do_handler_double_fault(exception_frame_t * frame) {
	do_default_handler(frame, "Double Fault.");
}

void do_handler_invalid_tss(exception_frame_t * frame) {
	do_default_handler(frame, "Invalid TSS");
}

void do_handler_segment_not_present(exception_frame_t * frame) {
	do_default_handler(frame, "Segment Not Present.");
}

void do_handler_stack_segment_fault(exception_frame_t * frame) {
	do_default_handler(frame, "Stack-Segment Fault.");
}

void do_handler_general_protection(exception_frame_t * frame) {
	do_default_handler(frame, "General Protection.");
}

void do_handler_page_fault(exception_frame_t * frame) {
	do_default_handler(frame, "Page Fault.");
}

void do_handler_fpu_error(exception_frame_t * frame) {
	do_default_handler(frame, "X87 FPU Floating Point Error.");
}

void do_handler_alignment_check(exception_frame_t * frame) {
	do_default_handler(frame, "Alignment Check.");
}

void do_handler_machine_check(exception_frame_t * frame) {
	do_default_handler(frame, "Machine Check.");
}

void do_handler_smd_exception(exception_frame_t * frame) {
	do_default_handler(frame, "SIMD Floating Point Exception.");
}

void do_handler_virtual_exception(exception_frame_t * frame) {
	do_default_handler(frame, "Virtualization Exception.");
}

void do_handler_control_exception(exception_frame_t * frame){
    do_default_handler(frame, "control Exception.");
}
/****************************************************************************************************** */

//对IDT表内某项进行设置函数
void gate_desc_set(gate_desc_t * desc, uint16_t selector, uint32_t offset, uint16_t attr)
{
    desc->offset15_0 = offset & 0xFFFF;
    desc->selector = selector;
    desc->attr = attr;
    desc->offset31_16 = (offset >> 16) & 0xFFFF;
}

//中断控制器初始化
static void init_pic(void)
{
    //初始化第一块8259芯片
    outb(PIC0_ICW1, PIC_ICW1_ALWAYS_1 | PIC_ICW1_ICW4);
    outb(PIC0_ICW2, IRQ0_PIC_START);
    outb(PIC0_ICW3, 1 << 2);
    outb(PIC0_ICW4, PIC_ICW4_8086);
        
    //初始化第二块8259芯片
    outb(PIC1_ICW1, PIC_ICW1_ALWAYS_1 | PIC_ICW1_ICW4);
    outb(PIC1_ICW2, IRQ0_PIC_START + 8);
    outb(PIC1_ICW3, 2);
    outb(PIC1_ICW4, PIC_ICW4_8086);

    //屏蔽掉所有中断，暂时不响应
    outb(PIC0_IMR, 0xFF & ~(1 << 2));
    outb(PIC1_IMR, 0xFF);

}

//IDT表初始化函数
void irq_init(void)
{
    //选择子=代码段，偏移=中断处理函数入口地址
    for(int i = 0; i < IDT_TABLE_NR; i++)
    {
        gate_desc_set(idt_table + i, KERNEL_SELECTOR_CS, (uint32_t)exception_handler_unknown, 
        GATE_P_PRESENT | GATE_DPL0 | GATE_TYPE_INT);
    }  
    
    //设置异常处理接口
    irq_install(IRQ0_DE, exception_handler_divider);
    irq_install(IRQ1_DB, exception_handler_Debug);
	irq_install(IRQ2_NMI, exception_handler_NMI);
	irq_install(IRQ3_BP, exception_handler_breakpoint);
	irq_install(IRQ4_OF, exception_handler_overflow);
	irq_install(IRQ5_BR, exception_handler_bound_range);
	irq_install(IRQ6_UD, exception_handler_invalid_opcode);
	irq_install(IRQ7_NM, exception_handler_device_unavailable);
	irq_install(IRQ8_DF, exception_handler_double_fault);
	irq_install(IRQ10_TS, exception_handler_invalid_tss);
	irq_install(IRQ11_NP, exception_handler_segment_not_present);
	irq_install(IRQ12_SS, exception_handler_stack_segment_fault);
	irq_install(IRQ13_GP, exception_handler_general_protection);
	irq_install(IRQ14_PF, exception_handler_page_fault);
	irq_install(IRQ16_MF, exception_handler_fpu_error);
	irq_install(IRQ17_AC, exception_handler_alignment_check);
	irq_install(IRQ18_MC, exception_handler_machine_check);
	irq_install(IRQ19_XM, exception_handler_smd_exception);
	irq_install(IRQ20_VE, exception_handler_virtual_exception);
    irq_install(IRQ21_CP, exception_handler_control_exception);

    //加载IDT表到IDTR寄存器，用封装好的内联汇编代码
    lidt((uint32_t)idt_table, sizeof(idt_table));

    //初始化中断控制器
    init_pic();
}

//重新设置idt表，将中断号与中断处理函数对应起来
//参数：中断号，对应中断处理函数的地址
int irq_install(int irq_num, irq_handler_t handler)
{
    if(irq_num >= IDT_TABLE_NR)
    {
        return -1;
    }

    gate_desc_set(idt_table + irq_num, KERNEL_SELECTOR_CS, (uint32_t)handler, GATE_P_PRESENT | GATE_DPL0 | GATE_TYPE_INT);
    return 0;
}

//关闭全局中断
void irq_disable_gloabal(void)
{
    cli();
}
//开启全局中断
void irq_enable_global(void)
{
    sti();
}
//8259芯片内部特定中断口的开启
void irq_enable(int irq_num)
{
    if(irq_num < IRQ0_PIC_START)
    {
        return;
    }
    irq_num -= IRQ0_PIC_START;
    if(irq_num < 8)//说明是第一片8259中的中断  
    {
        uint8_t mask = inb(PIC0_IMR) & ~(1 << irq_num);
        outb(PIC0_IMR, mask);
    }
    else//第二片8259
    {
        irq_num -= 8;
        uint8_t mask = inb(PIC1_IMR) & ~(1 << irq_num);
        outb(PIC1_IMR, mask);        
    }
}
//8259芯片内部特定中断口的关闭
void irq_disable(int irq_num)
{
    if(irq_num < IRQ0_PIC_START)
    {
        return;
    }
    irq_num -= IRQ0_PIC_START;
    if(irq_num < 8)//说明是第一片8259中的中断
    {
        uint8_t mask = inb(PIC0_IMR) | (1 << irq_num);
        outb(PIC0_IMR, mask);
    }
    else//第二片8259
    {
        irq_num -= 8;
        uint8_t mask = inb(PIC1_IMR) | (1 << irq_num);
        outb(PIC1_IMR, mask);        
    }
}

//告诉8259中断控制器，中断中的内容已经处理完成了，后面再有中断就可以继续执行了
void pic_send_eoi(int irq_num)
{
    irq_num -= IRQ0_PIC_START;
    if(irq_num >= 8)
    {
        outb(PIC1_OCW2, PIC_OCW2_EOI);
    }
    outb(PIC0_OCW2, PIC_OCW2_EOI);
}


//进入临界区,关中断，禁止切换进程
irq_state_t irq_enter_protection(void)
{
    irq_state_t state = read_eflags(); //读取eflags寄存器中的IF标志位，获得当前中断状态
    irq_disable_gloabal();
    return state;
}

//退出临界区，将中断状态恢复到进入临界区之前
void irq_leave_protection(irq_state_t state)
{
    write_eflags(state);
}

