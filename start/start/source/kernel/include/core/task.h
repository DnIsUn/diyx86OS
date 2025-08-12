#ifndef TASK_H
#define TASK_H

#include "comm/types.h"
#include "cpu/cpu.h"
#include "tools/list.h"

#define TASK_NAME_SIZE 32
#define TASK_TIME_SLICE_DEFAULT 10

//task_t结构体来描述一个进程
typedef struct _task_t
{
    //当前进程的状态
    enum
    {
        TASK_CREATED,
        TASK_RUNNING,
        TASK_SLEEP,
        TASK_READY,
        TASK_WAITTING,
    }state;

    char name[TASK_NAME_SIZE]; //进程名称

    tss_t tss; //tss结构
    int tss_sel; //tss在GDT表中的选择子

    list_node_t run_node; //用于将该进程插入到就绪队列或者睡眠/延时队列中
    list_node_t all_node; //用于将该进程插入到已经创建的进程队列中
    list_node_t wait_node; //用于将该进程插入到计数信号量的等待队列中

    int slice_ticks; //经过多少个tick(8253芯片10ms)后，进程必须放弃CPU了
    int time_ticks;
    int sleep_ticks; //进程延时时间，经过多少个tick(8253芯片10ms)

}task_t;


//task初始化
//参数：task结构体，进程名字，程序入口地址，栈顶指针
int task_init(task_t * task, const char * name, uint32_t entry, uint32_t esp);
//任务切换函数
void task_switch_from_to(task_t * from, task_t * to);
//进程定时相关处理
void task_time_tick(void);


//任务管理器结构体
typedef struct _task_manager_t
{
    task_t * curr_task; //当前正在执行的进程
    list_t ready_list; //就绪队列
    list_t task_list; //所有已创建的进程
    list_t sleep_list; //睡眠队列，延时队列

    task_t first_task; //描述init_main进程的task结构体
    task_t idle_task; //空闲进程，当就绪队列为空时，进程切换会出现问题，需要一个空闲进程来占位
}task_manager_t;


//初始化任务管理器
void task_manager_init(void);
//初始化主进程init_main
void task_first_init(void);
//从任务管理器中取出主进程task结构体
task_t * task_first_task(void);


/**************************就绪队列************************** */
//将进程设置为就绪状态
void task_set_ready(task_t * task);
//将进程从就绪队列中删除
void task_set_block(task_t * task);
/************************************************************ */


//返回当前正在运行的进程
task_t * task_current(void);
//返回下一个要运行的进程
task_t * task_next_run(void);
//让进程主动放弃CPU
int sys_sched_yield(void);
//分配任务
void task_dispatch(void);


/**************************延时队列************************** */
//进程延时多少ms
void sys_sleep(uint32_t ms); 
//将进程插入到延时队列
void task_set_sleep(task_t * task, uint32_t ticks);
//将进程从延时队列移出
void task_set_wakeup(task_t * task);
/************************************************************ */




#endif

