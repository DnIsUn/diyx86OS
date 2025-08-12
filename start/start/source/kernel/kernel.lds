/*链接脚本，对kernel的代码和数据进行分区*/
SECTIONS{
    . = 0x10000;   /*设置起始地址，将.text段放在64kb地址处*/

    .text : {
        *(.text) /*将所有相同类型的段合并*/
    }
           
    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .bss : {
        *(.bss)
    }
}                                                                                                                         