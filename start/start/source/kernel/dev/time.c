#include "dev/time.h"
#include "comm/types.h"
#include "os_cfg.h"
#include "cpu/irq.h"
#include "comm/cpu_instr.h"
#include "core/task.h"

static uint32_t sys_tick;

//定时器中断处理函数
void do_handler_time(exception_frame_t * frame)
{
    sys_tick++;
    pic_send_eoi(IRQ0_TIMER);

    task_time_tick(); //进程定时相关，一定要放在pic_send_eoi(IRQ0_TIMER);后面
}

//定时器硬件初始化
static void init_pit(void)
{
    //计数值=时钟频率*要定时的时间ms/1000
    uint32_t reload_count = PIT_OSC_FREQ * OS_TICKS_MS / 1000;
    //对定时器0进行配置，工作在16位模式下，采用模式3
    outb(PIT_COMMAND_MODE_PORT, PIT_CHANNEL | PIT_LOAD_LOHI | PIT_MODE3);
    /*****为定时器0设置初始计数值*****/
    //低八位
    outb(PIT_CHANNEL0_DATA_PORT, reload_count & 0xFF);
    //高八位
    outb(PIT_CHANNEL0_DATA_PORT, (reload_count >> 8) & 0xFF);
    //配置定时器0中断号对应的中断处理函数，在IDT表中
    irq_install(IRQ0_TIMER, exception_handler_time);
    //使能定时器0
    irq_enable(IRQ0_TIMER);
}

//定时器初始化
void time_init(void)
{
    sys_tick = 0;
    init_pit();
}
