#include "os_cfg.h"

    .text
    .extern kernal_init
    .global _start
    .extern init_main

# loader_32通过将64kb处地址强转成(void (*)(boot_info_t *)类型跳转到此处
# 这时_start:就相当于void start (boot_info_t * boot_info)
_start:
    # 下面进行利用栈取出loader_32传入的参数，现在start相当于被调函数
    # 1.保存原来的ebp，并将esp给ebp
    push %ebp
    mov %esp, %ebp
    # 2.通过ebp+偏移取调用者（loader_32）传入的参数，放到eax寄存器中
    mov 0x8(%ebp), %eax
    # 3.将取到的参数压入栈中
    push %eax
    # 下面跳转到init.c中执行
    call kernel_init
    # jmp 虚拟地址；通过选择子:偏移量的形式跳转到gdt_reload，这里的代码段选择子会自动加载到CS寄存器中
    jmp $KERNEL_SELECTOR_CS , $gdt_reload


# 再重新加载GDT表中数据段的选择子到各个数据段寄存器中，执行完成后再跳回init.c中执行init_main
gdt_reload:
    mov $KERNEL_SELECTOR_DS, %ax
	mov %ax, %ds
	mov %ax, %ss
	mov %ax, %es
	mov %ax, %fs
	mov %ax, %gs

    mov $(stack + KERNEL_STACK_SIZE), %esp
    jmp init_main

# 设置栈区域
    .bss
.comm stack, KERNEL_STACK_SIZE


# 中断处理函数的宏定义，因为中断返回需要用iret指令，而c函数中的返回用的是ret指令，所以需要写在汇编中
.macro exception_handler name num with_err_code # 相当于#define exception_handler(name, num, with_err_code) 
    .text
    .extern do_handler_\name
    .global exception_handler_\name
exception_handler_\name:
    # 现场保护，将寄存器值压栈
    .if \with_err_code == 0
        push $0
    .endif

    push $\num   # 压入错误号
    pusha   #  通用寄存器压栈
    push %ds
    push %es
    push %fs
    push %gs

    # 压入这时的栈顶指针的值，也就是gs的地址，将保护的现场作为一个结构体传参给c函数
    push %esp
    call do_handler_\name # 跳到irq.c中执行
    add $(1*4), %esp    # 将esp加4，相当于将上上步压入的值出栈

    # 恢复寄存器值
    pop %gs
    pop %fs
    pop %es
    pop %ds
    popa

    add $(2*4), %esp    # 错误码出栈

    iret # 中断返回指令
.endm

# 处理缺省异常
exception_handler unknown, -1, 0
# 除0异常
exception_handler divider, 0, 0
exception_handler Debug, 1, 0
exception_handler NMI, 2, 0
exception_handler breakpoint, 3, 0
exception_handler overflow, 4, 0
exception_handler bound_range, 5, 0
exception_handler invalid_opcode, 6, 0
exception_handler device_unavailable, 7, 0
exception_handler double_fault, 8, 1
exception_handler invalid_tss, 10, 1
exception_handler segment_not_present, 11, 1
exception_handler stack_segment_fault, 12, 1
exception_handler general_protection, 13, 1
exception_handler page_fault, 14, 1
exception_handler fpu_error, 16, 0
exception_handler alignment_check, 17, 1
exception_handler machine_check, 18, 0
exception_handler smd_exception, 19, 0
exception_handler virtual_exception, 20, 0
exception_handler control_exception, 21, 1

# 定时器中断
exception_handler time, 0x20, 0



	.text
	.global simple_switch
simple_switch:
	movl 4(%esp), %eax   # 取from->stack
	movl 8(%esp), %edx   # 取to->stack

	# 保存前一任务的状态
	push %ebp
	push %ebx
	push %esi
	push %edi

	# 切换栈
	mov %esp, (%eax)    # from->stack = esp
  	mov %edx, %esp      # esp = to->stack

	# 加载下一任务的栈
	pop %edi
	pop %esi
	pop %ebx
	pop %ebp
  	ret
