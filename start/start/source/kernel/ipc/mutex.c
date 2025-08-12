#include "cpu/irq.h"
#include "ipc/mutex.h"

void mutex_init(mutex_t * mutex)
{
    mutex->locker_count = 0;
    mutex->owner = (task_t*)0;
    list_init(&mutex->wait_list);
}

//加锁，支持一个进程反复上锁
void mutex_lock(mutex_t * mutex)
{
    irq_state_t state = irq_enter_protection();

    task_t * curr = task_current();
    if(mutex->locker_count == 0)//没上锁
    {
        mutex->locker_count++;
        mutex->owner = curr;
    }
    else if(mutex->owner == curr)//自己上的锁
    {
        mutex->locker_count++;
    }
    else//别人上的锁
    {
        task_set_block(curr);
        list_insert_last(&mutex->wait_list, &curr->wait_node);
        task_dispatch();
    }

    irq_leave_protection(state);
}

//解锁，只能自己解锁
void mutex_unlock(mutex_t * mutex)
{
    irq_state_t state = irq_enter_protection();
    task_t * curr = task_current();
    if(mutex->owner == curr)
    {
        if(--mutex->locker_count == 0)
        {
            mutex->owner = (task_t *)0;
            if(list_count(&mutex->wait_list))
            {
                list_node_t * task_node = list_remove_first(&mutex->wait_list);
                task_t * task = list_node_parent(task_node, task_t, wait_node);
                task_set_ready(task);

                mutex->locker_count = 1;
                mutex->owner = task;

                task_dispatch();
            }
        }
    }


    irq_leave_protection(state);
}


