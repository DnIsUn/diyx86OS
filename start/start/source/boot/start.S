/**
 * 自己动手写操作系统
 *
 * 系统引导部分，启动时由硬件加载运行，然后完成对二级引导程序loader的加载
 * 该部分程序存储于磁盘的第1个扇区，在计算机启动时将会由BIOS加载到0x7c00处
 * 之后，将由BIOS跳转至0x7c00处开始运行
 * 
 * 作者：李述铜
 * 联系邮箱: 527676163@qq.com
 */
	#include "boot.h"

  	# 16位代码，务必加上
  	.code16
 	.text
	.global _start
	.extern boot_entry
# 被加载到内存0x7c00处运行
_start:
	# 初始化段寄存器，将段基地址设为0
	mov $0, %ax
	mov %ax, %ds
	mov %ax, %ss
	mov %ax, %es
	mov %ax, %fs
	mov %ax, %gs

	# 将栈顶指针地址设为0x7x00
	mov $_start, %esp

	# 利用bios软中断，INT10显示字符
	mov $0xe, %ah
	mov $'L', %al
	int $0x10	# 调用软中断int10


# 以下是boot将loader从磁盘读取到内存的代码
read_loader:
	mov $0x8000, %bx	# 设置要加载到内存的地址
	mov $0x2,  %ah
	mov $0x2, %cx	# 设置柱面和开始扇区
	mov $64, %al	# 设置扇区数
	mov $0x0080, %dx	# 设置磁头和驱动器
	int $0x13	# 调用软中断13，读磁盘
	jc read_loader	# jc指令检查CF标志位是否为1，若为1则跳转
	
	# 以下从boot汇编代码跳转到boot的c代码
	jmp boot_entry

	jmp .
	
	# 引导结束段
	.section boot_end, "ax"
boot_sig: .byte 0x55, 0xaa
