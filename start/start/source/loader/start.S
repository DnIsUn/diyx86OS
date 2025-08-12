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

  	# 16位代码，务必加上
  	.code16
 	.text
	.global _start
	.extern loader_entry

_start:
	jmp loader_entry

	# 以下为32位代码，从loader_16.c开启保护模式后，远跳转过来的
	.code32
	.text
	.global protect_mode_entry
	.extern loader_kernal
# 保护模式的入口处
protect_mode_entry:
	# 通过qemu查看寄存器发现这些寄存器仍然运行在16位模式下，通过以下命令将其转到32位
	mov $16, %ax
	mov %ax, %ds
	mov %ax, %ss
	mov %ax, %es
	mov %ax, %fs
	mov %ax, %gs
	# 下面跳转到loader_32中执行
	jmp $8, $loader_kernel

