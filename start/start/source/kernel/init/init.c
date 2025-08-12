#include "init.h"
#include "comm/boot_info.h"
#include "cpu/cpu.h"
#include "cpu/irq.h"
#include "dev/time.h"
#include "tools/log.h"
#include "os_cfg.h"
#include "tools/klib.h"
#include "core/task.h"
#include "comm/cpu_instr.h"
#include "tools/list.h"
#include "ipc/sem.h"


//内核入口函数，kernel_init执行完之后会回到init/start.s
void kernel_init (boot_info_t * boot_info) 
{

    cpu_init();
    log_init();
    irq_init();  
    time_init();
    
    task_manager_init();

}

static task_t init_task; //描述init_task进程的task结构体
static uint32_t init_task_stack[1024]; //init_task进程的栈空间
static sem_t sem;//定义一个信号量

void init_task_entry(void)
{
    int count = 0;
    for(;;)
    {
        //sem_wait(&sem); //等信号
        log_printf("init task: %d", count++);
        //sys_sleep(1000);
    }
}


void init_main(void)
{

    log_printf("Kernel is runniing...");
    log_printf("Version: %s  %s", OS_VERSION, "diyx86 os");
    log_printf("%d %d %x %c", 123456, -123, 0x12345, 'a');
    

    task_init(&init_task, "init task" ,(uint32_t)(init_task_entry), (uint32_t)&init_task_stack[1024]);
    task_first_init();

    sem_init(&sem, 0); //信号量初始化

    irq_enable_global(); //打开全局中断
    int count = 0;
    for(;;)
    {
        log_printf("first task: %d", count++);
        //sem_notify(&sem);//发信号
        //sys_sleep(1000);
    }

}
