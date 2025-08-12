/*放进程间同步和通信的相关代码*/
//计数信号量
#ifndef SEM_H
#define SEM_H

#include "tools/list.h"

//计数信号量结构体
typedef struct _sem_t
{
    int count;
    list_t wait_list;
}sem_t;

//初始化计数信号量
void sem_init(sem_t * sem, int init_count);

//等信号
void sem_wait(sem_t * sem);
//发信号
void sem_notify(sem_t * sem);

//获取当前信号量的计数值
int sem_count(sem_t * sem);

#endif
