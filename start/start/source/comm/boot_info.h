/*
该头文件用于存放程序需要的一些数据信息
*/
#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include "types.h"
#define BOOT_RAM_REGION_MAX 10

//用于管理检测内存容量的结构体
typedef struct _boot_info_t {
    struct{
        uint32_t start;
        uint32_t size;
    }ram_region_cfg[BOOT_RAM_REGION_MAX];

    int ram_region_count;

}boot_info_t;

#define SECTOR_SIZE 512 //定义磁盘扇区大小为512字节
#define SYS_KERNEL_LOAD_ADDR (1024 * 1024)  //将操作系统加载到1M内存地址处

#endif