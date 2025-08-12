__asm__(".code16gcc");  //告诉编译器，以下代码在16位模式下运行
#include "loader.h"

//用于管理检测内存容量的结构体
boot_info_t boot_info;

//显示字符串函数
static void show_msg(const char* msg)
{
    char c;
    while((c = *msg++) != '\0')
    {        
        __asm__ __volatile__(
            "mov $0xe, %%ah\n\t"
            "mov %[ch], %%al\n\t"
            "int $0x10"::[ch]"r"(c)
        );

    }
}

//内存检测函数  
static void detect_memory(void)
{
    uint32_t contID = 0;
    SMAP_entry_t samp_entry;
    uint32_t signature, bytes;

    show_msg("try to detect memory:");

    boot_info.ram_region_count = 0;
    for(int i=0;i<BOOT_RAM_REGION_MAX;i++)
    {
        SMAP_entry_t * entry = &samp_entry;
        __asm__ __volatile__(
            "int $0x15" //通过汇编启动软中断15
            : "=a"(signature), "=c"(bytes), "=b"(contID)    //输出操作数
            : "a"(0xE820), "b"(contID), "c"(24), "d"(0x534D4150), "D"(entry)
        );
    
        if(signature != 0x534D4150)//判断eax寄存器的值，
        {
            show_msg("failed\r\n");
            return;
        }
        if(bytes > 20 && (entry->ACPI & 0x0001) == 0)
        {
            continue;
        }
        if(entry->Type == 1)
        {
            boot_info.ram_region_cfg[boot_info.ram_region_count].start = entry->BaseL;
            boot_info.ram_region_cfg[boot_info.ram_region_count].size = entry->LengthL;
            boot_info.ram_region_count++;
        }
        if(contID == 0)
        {
            break;
        }
    }
    
    show_msg("ok!\r\n");
}

//定义GDT表
uint16_t gdt_table[][4] = {
    {0, 0, 0, 0},
    {0xFFFF, 0x0000, 0x9a00, 0x00cf},
    {0xFFFF, 0x0000, 0x9200, 0x00cf},
};                            

//切换至保护模式
static void enter_protect_mode(void)
{
    //1.关中断
    cli();

    //2.打开A20地址线
    //将0x92端口数据读出，并将第1位改为1后写回
    uint8_t v = inb(0x92);
    outb(0x92, v | 0x2);

    //3.加载GDT表
    lgdt((uint32_t)gdt_table, sizeof(gdt_table));

    //4.设置CR0，打开保护模式的使能位
    //将CR0寄存器的值读出，并将最低位置1后写回
    uint32_t cr0 = read_cr0();
    write_cr0(cr0 | (1 << 0));

    //5.远跳转，将流水线清空
    far_jump(8, (uint32_t)protect_mode_entry);
}

/*
loader_16的主函数
loader_entry是做调用OS代码的准备工作，包括检查内存和切换至保护模式
*/
void loader_entry(void)
{
    show_msg("....loading...\n\r");
    //检查内存
    detect_memory();
    //切换至保护模式
    enter_protect_mode();
     for(;;) {}
}