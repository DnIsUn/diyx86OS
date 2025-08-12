/*
该头文件主要用于存放ELF文件中的数据类型
*/
#ifndef ELF_H
#define ELF_H

#include "types.h"

//ELF结构体中一些数据类型
typedef uint32_t Elf32_Addr;
typedef uint16_t Elf32_Half;
typedef uint32_t Elf32_Off;
typedef uint32_t Elf32_Sword;
typedef uint32_t Elf32_Word;

#define EI_NIDENT 16

//ELF头结构体 
#pragma pack(1) //字节对齐为1字节，也就是防止填充空字节
typedef struct {
    char e_ident[EI_NIDENT];    //用于检查ELF文件
    Elf32_Half e_type;
    Elf32_Half e_machine;
    Elf32_Word e_version;
    Elf32_Addr e_entry; //表示程序的入口地址
    Elf32_Off e_phoff;  //表示programe header table在整个文件中的偏移量
    Elf32_Off e_shoff;
    Elf32_Word e_flags;
    Elf32_Half e_ehsize;
    Elf32_Half e_phentsize;
    Elf32_Half e_phnum; //programe header table表项的数量
    Elf32_Half e_shentsize;
    Elf32_Half e_shnum;
    Elf32_Half e_shstrndx;
}Elf32_Ehdr;

#define PT_LOAD 1

//ELF中programe header table表项
typedef struct {
    Elf32_Word p_type;  //判断该表项对应的某段文件内容的类型
    Elf32_Off p_offset; //本表项对应的文件内容在整个文件中的偏移量
    Elf32_Addr p_vaddr;
    Elf32_Addr p_paddr; //存放目的地址
    Elf32_Word p_filesz;  //本表项对应的该段文件内容的大小
    Elf32_Word p_memsz; //p_filesz + .bss段的清零区域 = p_memsz
    Elf32_Word p_flags;
    Elf32_Word p_align;
} Elf32_Phdr;

#pragma pack()

#endif
