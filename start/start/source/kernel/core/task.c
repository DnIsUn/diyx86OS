#include "core/task.h"
#include "tools/klib.h"
#include "os_cfg.h"
#include "cpu/cpu.h"
#include "tools/log.h"
#include "comm/cpu_instr.h"
#include "cpu/irq.h"

static uint32_t idle_task_stack[IDLE_STACK_SIZE]; //idle_task进程,空闲进程的栈空间

//定义任务管理器
static task_manager_t task_manager;

//tss初始化
//参数：进程的task结构体，进程程序入口地址，栈顶指针
static int tss_init(task_t * task, uint32_t entry, uint32_t esp)
{
    int tss_sel = gdt_alloc_desc(); //从GDT表中找到空闲项的索引
    if(tss_sel < 0)
    {
        log_printf("alloc tss failed.\r\n");
        return -1;
    }

    segment_desc_set(tss_sel, (uint32_t)&task->tss, sizeof(tss_t), 
        SEG_P_PRESENT | SEG_DPL0 | SEG_TYPE_TSS);

    //将tss清空
    kernel_memset(&task->tss, 0, sizeof(tss_t));
    task->tss.eip = entry;
    task->tss.esp = task->tss.esp0 = esp;
    task->tss.ss = task->tss.ss0 = KERNEL_SELECTOR_DS;
    task->tss.es = task->tss.ds = task->tss.fs = task->tss.gs = KERNEL_SELECTOR_DS;
    task->tss.cs = KERNEL_SELECTOR_CS;
    task->tss.eflags = EFLAGS_DEFAULT | EFLAGS_IF;
    task->tss_sel = tss_sel;

    return 0;
}


//task结构体初始化
//参数：task结构体，进程名字，程序入口地址，栈顶指针
int task_init(task_t * task, const char * name, uint32_t entry, uint32_t esp)
{
    ASSERT(task != (task_t *)0);

    tss_init(task, entry, esp); //tss结构体初始化
    kernel_strncmp(task->name, name, TASK_NAME_SIZE); //进程名字初始化
    task->state = TASK_CREATED; //初始化进程状态
    task->time_ticks = TASK_TIME_SLICE_DEFAULT; //初始化进程运行时间片 = TASK_TIME_SLICE_DEFAULT * 10ms
    task->slice_ticks = task->time_ticks;
    task->sleep_ticks = 0;

    list_node_init(&task->all_node);
    list_node_init(&task->run_node);
    list_node_init(&task->wait_node);

    irq_state_t state = irq_enter_protection();//进入临界区
    task_set_ready(task); //将进程设置为就绪状态，将run_node插入到就绪队列
    list_insert_last(&task_manager.task_list, &task->all_node); //将all_node插入到任务管理器中的已创建队列
    irq_leave_protection(state);//退出临界区

    return 0;
}


//在汇编中实现，保存状态
//void simple_switch (uint32_t ** from, uint32_t * to);

//任务切换函数
void task_switch_from_to(task_t * from, task_t * to)
{
    switch_to_tss(to->tss_sel);
    //simple_switch(&from->stack, to->stack);
}

//进程定时相关处理
void task_time_tick(void)
{
    task_t * curr_task = task_current();

    if(--curr_task->slice_ticks == 0) //100ms到啦
    {
        curr_task->slice_ticks = curr_task->time_ticks;                             

        task_set_block(curr_task);//将进程从就绪队列中删除
        task_set_ready(curr_task);//再讲进程插入到就绪队列尾部

        task_dispatch();
    }

    //扫描睡眠队列，看哪个进程睡眠时间到了
    list_node_t * curr = list_first(&task_manager.sleep_list);
    while(curr)
    {
        list_node_t * next = list_node_next(curr);
        task_t * task = list_node_parent(curr, task_t, run_node);
        if(--task->sleep_ticks == 0)//到时间啦
        {
            task_set_wakeup(task);//从睡眠队列移出
            task_set_ready(task);//插入到就绪队列尾
        }
        curr = next;
    }

    task_dispatch();
}

//初始化空闲进程
static void idle_task_entry(void)
{
    for(;;)
    {
        hlt();
    }
}

//任务管理器初始化
void task_manager_init(void)
{
    list_init(&task_manager.ready_list);
    list_init(&task_manager.task_list);
    list_init(&task_manager.sleep_list);
    task_manager.curr_task = (task_t *)0;
    task_init(&task_manager.idle_task, "idle_task", (uint32_t)idle_task_entry, (uint32_t)(idle_task_stack + IDLE_STACK_SIZE));

}

//初始化主进程init_main
void task_first_init(void)
{
    task_init(&task_manager.first_task, "first task" ,0, 0);
    write_tr(task_manager.first_task.tss_sel);//将选择子写入tr寄存器
    task_manager.curr_task = &task_manager.first_task;
}

//从任务管理器中取出主进程task结构体
task_t * task_first_task(void)
{
    return &task_manager.first_task;
}

//将进程设置为就绪状态
void task_set_ready(task_t * task)
{
    if(task == &task_manager.idle_task)
    {
        return;
    }
    list_insert_last(&task_manager.ready_list, &task->run_node);
    task->state = TASK_READY;
}

//将进程从就绪队列中删除
void task_set_block(task_t * task)
{
    if(task == &task_manager.idle_task)
    {
        return;
    }
    list_remove(&task_manager.ready_list, &task->run_node);
}

//返回当前正在运行的进程
task_t * task_current(void)
{
    return task_manager.curr_task;
}

//返回下一个要运行的进程
task_t * task_next_run(void)
{
    if(list_count(&task_manager.ready_list) == 0)//如果就绪队列为空，则运行空闲对列
    {
        return &task_manager.idle_task;
    }

    list_node_t * task_node = list_first(&task_manager.ready_list);
    return list_node_parent(task_node, task_t, run_node);
}

//让进程主动放弃CPU
int sys_sched_yield(void)
{
    irq_state_t state = irq_enter_protection();//进入临界区
    //判断就绪队列中是否还有其他任务
    if(list_count(&task_manager.ready_list) > 1)
    {
        task_t * curr_task = task_current();

        task_set_block(curr_task); //将当前进程从就绪队列中删除
        task_set_ready(curr_task); //将当前进程加入到就绪队列尾部

        //任务切换：从当前进程切换到当前就绪队列头部进程
        task_dispatch();
    }
    irq_leave_protection(state);//退出临界区
    return 0;
}

//分配任务
void task_dispatch(void)
{
    irq_state_t state = irq_enter_protection();//进入临界区

    task_t * to = task_next_run();
    if(to != task_manager.curr_task)//要切换的任务与当前任务不一样
    {
        task_t * from = task_current();
        task_manager.curr_task = to;
        to->state = TASK_RUNNING;
        task_switch_from_to(from, to);
    }

    irq_leave_protection(state);//退出临界区
}



//将进程插入到延时队列
void task_set_sleep(task_t * task, uint32_t ticks)
{
    if(ticks == 0)
    {
        return;
    }

    task->sleep_ticks = ticks;
    task->state = TASK_SLEEP;
    list_insert_last(&task_manager.sleep_list, &task->run_node);
}

//将进程从延时队列移出
void task_set_wakeup(task_t * task)
{
    list_remove(&task_manager.sleep_list, &task->run_node);
}

//进程延时多少ms
//将进程从就绪队列头移到睡眠队列，并切换进程
void sys_sleep(uint32_t ms)
{
    irq_state_t state = irq_enter_protection();

    task_set_block(task_manager.curr_task);//将当前进程从就绪队列中删除
    task_set_sleep(task_manager.curr_task, (ms + (OS_TICKS_MS - 1))/ OS_TICKS_MS);

    task_dispatch();//切换下一个进程

    irq_leave_protection(state);
}
