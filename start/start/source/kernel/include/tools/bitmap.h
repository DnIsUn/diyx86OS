/*内存管理用到的位图数据结构*/
#ifndef BITMAP_H
#define BITMAP_H

#include "comm/types.h"

typedef struct _bitmap_t
{
    int bit_count; //位的数量
    uint8_t * bits; //一个字节8位
}bitmap_t;

//位图初始化
void bitmap_init(bitmap_t * bitmap, uint8_t * bits, int count, int init_bit);

#endif
