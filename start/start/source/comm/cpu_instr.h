/*
该头文件存放loader程序中一些需要用的内联汇编代码，并通过内联函数将其封装成函数
与普通函数不同，内联函数直接进行一个插入操作
*/
#ifndef CPU_INSTR_H
#define CPU_INSTR_H

#include "types.h"

//封装cli关中断指令
static inline void cli(void)
{
    __asm__ __volatile__("cli");
}

//封装sti开中断指令
static inline void sti(void)
{
    __asm__ __volatile__("sti");
}

//封装inb指令，从port端口中读取一个8位数据
static inline uint8_t inb(uint16_t port)
{
    uint8_t rv;
    //汇编代码：inb al, dx -----al存放读出的数据，dx存放端口，inb指令表示按字节方式去读
    __asm__ __volatile__("inb %[p], %[v]":[v]"=a"(rv) : [p]"d"(port));
    //v是输出参数，放在al寄存器，传递给rv
    //p是输入参数，通过port放在dx寄存器，传给p
    return rv;
}

//封装inw指令，从port端口中读取一个16位数据
static inline uint16_t inw(uint16_t port)
{
    uint16_t rv;
    //汇编代码：in ax, dx -----in指令表示按16位方式去读
    __asm__ __volatile__("in %[p], %[v]":[v]"=a"(rv) : [p]"d"(port));
    return rv;
}

//封装outb指令，将一个8位数据data写入port端口
static inline void outb(uint16_t port, uint8_t data)
{
    //outb al, dx  -----al存放要写入的数据，dx存放端口
    __asm__ __volatile__("outb %[v], %[p]"::[p]"d"(port), [v]"a"(data));
}

//封装 加载GDT表 指令
static inline void lgdt(uint32_t start, uint32_t size)//传入gdt表起始地址和大小
{
    //gdt结构体保存了关于gdt_table的一些信息，GDTR寄存器
    struct{
        uint16_t limit;//长度
        uint16_t start15_0;//起始地址的低16位3
        uint16_t start31_16;//起始地址的高16位
    }gdt;
    
    //用传入参数初始化gdt结构体
    gdt.start31_16 = start >> 16;//取start的高16位
    gdt.start15_0 = start & 0xFFFF;
    gdt.limit = size -1;

    __asm__ __volatile__("lgdt %[g]"::[g]"m"(gdt));
}

//封装 加载IDT表 指令
static inline void lidt(uint32_t start, uint32_t size)//传入idt表起始地址和大小
{
    //idt结构体保存了关于idt_table的一些信息，IDTR寄存器
    struct{
        uint16_t limit;//长度
        uint16_t start15_0;//起始地址的低16位3
        uint16_t start31_16;//起始地址的高16位
    }idt;
    
    //用传入参数初始化gdt结构体
    idt.start31_16 = start >> 16;//取start的高16位
    idt.start15_0 = start & 0xFFFF;
    idt.limit = size -1;

    __asm__ __volatile__("lidt %[g]"::[g]"m"(idt));
}

//封装 读取CR0寄存器 指令
static inline uint16_t read_cr0(void)
{
    uint32_t cr0;
    __asm__ __volatile__("mov %%cr0, %[v]":[v]"=r"(cr0));
    return cr0;
}

//封装 写入CR0寄存器 指令
static inline void write_cr0(uint32_t v)
{
    __asm__ __volatile__("mov %[v], %%cr0"::[v]"r"(v));
}

//封装 远跳转 指令
static inline void far_jump(uint32_t selector, uint32_t offset)
{
    uint32_t addr[] = {offset, selector};
    __asm__ __volatile__("ljmpl *(%[a])"::[a]"r"(addr)); //跳转至addr地址处
}

//封装 程序暂停 指令
static inline void hlt(void)
{
    __asm__ __volatile__("hlt"); //跳转至addr地址处
}

//写TssRegister，存放选择子
static inline void write_tr(uint16_t tss_sel)//传入在GDT表中的选择子
{
    __asm__ __volatile__("ltr %%ax"::"a"(tss_sel));
}

//读eflags寄存器
static inline uint32_t read_eflags(void)
{
    uint32_t eflags;

    __asm__ __volatile__("pushfl\n\tpopl %%eax":"=a"(eflags));
    return eflags;
}

//写入eflags寄存器
static inline void write_eflags(uint32_t eflags)
{
    __asm__ __volatile__("pushl %%eax\n\tpopfl"::"a"(eflags));
}


#endif