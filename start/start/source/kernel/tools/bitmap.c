#include "tools/bitmap.h"
#include "tools/klib.h"

//位图初始化
void bitmap_init(bitmap_t * bitmap, uint8_t * bits, int count, int init_bit)
{
    bitmap->bit_count = count;
    bitmap->bits = bits;

    int bytes;
    kernel_memset(bitmap->bits, init_bit ? 0xFF : 0, bytes);
}
