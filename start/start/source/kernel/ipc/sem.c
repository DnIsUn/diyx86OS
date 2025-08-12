#include "ipc/sem.h"
#include "core/task.h"
#include "cpu/irq.h"

//初始化计数信号量
void sem_init(sem_t * sem, int init_count)
{
    sem->count = init_count;
    list_init(&sem->wait_list);
}

//等信号
void sem_wait(sem_t * sem)
{
    irq_state_t state = irq_enter_protection();
    if(sem->count > 0)
    {
        sem->count--;
    }
    else
    {
        task_t * curr = task_current();
        task_set_block(curr);//将当前进程从就绪队列移出
        list_insert_last(&sem->wait_list, &curr->wait_node);//加入到计数信号量的等待队列
        task_dispatch();
    }
    irq_leave_protection(state);
}

//发信号
void sem_notify(sem_t * sem)
{
    irq_state_t state = irq_enter_protection();
    if(list_count(&sem->wait_list))
    {
        list_node_t * node = list_remove_first(&sem->wait_list);
        task_t * task = list_node_parent(node, task_t, wait_node);
        task_set_ready(task);
        task_dispatch();
    }
    else
    {
        sem->count++;
    }
    irq_leave_protection(state);
}

//获取当前信号量的计数值
int sem_count(sem_t * sem)
{
    irq_state_t state = irq_enter_protection();
    int count = sem->count;
    irq_leave_protection(state);
    return count;
}
