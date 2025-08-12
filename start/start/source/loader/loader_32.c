//进入保护模式后，可以访问整个4GB内存了
#include "loader.h"
#include "comm/elf.h"

//通过LBA模式从磁盘读取操作系统代码
static void read_disk(uint32_t sector, uint32_t sector_count, uint8_t * buf)//从哪个扇区读取，读取多少个扇区，读出来存放在buf中
{
    outb(0x1F6, (uint8_t)(0xE0));  //选择硬盘              
    outb(0x1F2, (uint8_t)(sector_count >> 8));  //写入扇区数量高8位
    outb(0x1F3, (uint8_t)(sector >> 24));   //写入起始扇区号最高8位
    outb(0x1F4, (uint8_t)(0)); //写入起始扇区号再高8位
    outb(0x1F5, (uint8_t)(0)); //写入起始扇区号再高8位

    outb(0x1F2, (uint8_t)sector_count);  //写入扇区数量低8位
    outb(0x1F3, (uint8_t)sector);   //写入起始扇区号最低8位
    outb(0x1F4, (uint8_t)(sector >> 8));    //写入起始扇区号再高8位
    outb(0x1F5, (uint8_t)(sector >> 16));   //写入起始扇区号再高8位

    outb(0x1F7, (uint8_t)(0x24));

    //下面开始读数据
    uint16_t * data_buf = (uint16_t *)buf;
    while(sector_count--)
    {
        //检查状态寄存器，判断是否就绪可以读了，若没有则一直等待判断
        while((inb(0x1F7) & 0x88) != 0x8) {}

        //开始读了，读一个扇区
        for(int i = 0; i < SECTOR_SIZE / 2; i++)
        {
            *data_buf++ = inw(0x1F0);//读的数据是16位的，而一个扇区是512字节，所以只需要读512/2次
        }
    }
}


//该函数用于解析elf文件，传入参数为要解析的elf文件的地址
//功能：从ELF文件中解析出代码段和数据段并写到对应的内存中(kernel 64kb处)，并返回kernel程序的入口地址(64kb处)
static uint32_t reload_elf_file(uint8_t * file_buffer)
{
    //从ELF文件首地址获取ELF头
    Elf32_Ehdr * elf_hdr = (Elf32_Ehdr *)(file_buffer);
    //对ELF文件进行简单检查
    if((elf_hdr->e_ident[0] != 0x7F) || (elf_hdr->e_ident[1] != 'E') || (elf_hdr->e_ident[2] != 'L') || (elf_hdr->e_ident[3] != 'F'))
    {
        return 0;  
    }
    //从ELF文件中提取相应的代码和数据
    for(int i = 0; i < elf_hdr->e_phnum; i++)
    {
        //通过文件基地址 + 偏移量 得到programe header table
        //+i来遍历表中每一个program header
        Elf32_Phdr * phdr = (Elf32_Phdr *)(file_buffer + elf_hdr->e_phoff) + i;

        if(phdr->p_type != PT_LOAD) //说明这个表项对应的这段文件内容是不能被加载的
        {
            continue;
        }

        //--------下面开始将文件内容进行拷贝---------
        uint8_t * src = file_buffer + phdr->p_offset;   //源地址
        uint8_t * dest = (uint8_t *)phdr->p_paddr; //目的地址  
        //开始复制，逐字节复制
        for(int j = 0; j < phdr->p_filesz; j++)
        {
            *dest++ = *src++;
        }
        //下面针对.bss段的清零区域赋值
        dest = (uint8_t *)phdr->p_paddr + phdr->p_filesz;
        for(int j = 0; j < phdr->p_memsz - phdr->p_filesz; j++)
        {
            *dest++ = 0;
        }
    }     
    return elf_hdr->e_entry;   
}


//死机函数
static void die(int code)
{
    for(;;) {}
}

/*
loader_32的主函数
loader_kernal的作用就是将操作系统代码(kernel.elf)从磁盘加载进内存，并跳转到操作系统代码(kernel)
*/
void loader_kernel(void)
{
    //从磁盘读取kernel.elf代码加载到内存1M地址处,100,500这两个参数是估计的
    read_disk(100, 500, (uint8_t *)SYS_KERNEL_LOAD_ADDR);

    //解析nernel.elf文件，在1M地址处
    uint32_t kernel_entry = reload_elf_file((uint8_t *)(SYS_KERNEL_LOAD_ADDR));
    if(kernel_entry == 0)
    {
        die(-1);   //  死机
    }

    //跳转至操作系统代码kernel/start.s，与boot跳转至loader的方法一样，kernel_entry是64KB
    ((void (*)(boot_info_t *))kernel_entry)(&boot_info);  
}


