/*放进程间同步和通信的相关代码*/
//互斥信号量==互斥锁
#ifndef MUTEX_H
#define MUTEX_H

#include "tools/list.h"
#include "core/task.h"

typedef struct _mutex_t
{
    task_t * owner;//现在持锁的进程是哪个
    list_t wait_list;//等待队列
    int locker_count;//上锁了多少次

}mutex_t;


void mutex_init(mutex_t * mutex);

//加锁
void mutex_lock(mutex_t * mutex);
//解锁
void mutex_unlock(mutex_t * mutex);

#endif
