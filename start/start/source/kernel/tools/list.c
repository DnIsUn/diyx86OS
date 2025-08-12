#include "tools/list.h"

//链表初始化
void list_init(list_t * list)
{
    list->first = list->last = (list_node_t *)0;
    list->count = 0;
}

//插入到链表头部
void list_insert_first(list_t * list, list_node_t * node)
{
    node->next = list->first;
    node->pre = (list_node_t *)0;

    if(list_is_empty(list))
    {
        list->first = list->last = node;
    }
    else
    {
        list->first->pre = node;
        list->first = node;
    }

    list->count++;
}
//插入到链表尾部
void list_insert_last(list_t * list, list_node_t * node)
{
    node->pre = list->last;
    node->next = (list_node_t *)0;

    if(list_is_empty(list))
    {
        list->first = list->last = node;
    }
    else
    {
        list->last->next = node;
        list->last = node;
    }

    list->count++;
}


//链表头部删除
list_node_t * list_remove_first(list_t * list)
{
    if(list_is_empty(list))
    {
        return (list_node_t *)0;
    }

    list_node_t * remove_node = list->first;
    list->first = remove_node->next;
    if(list->first == (list_node_t *)0)//说明链表中只有一个节点
    {
        list->last = (list_node_t *)0;
    }
    else
    {
        remove_node->next->pre = (list_node_t *)0;
    }

    remove_node->pre = remove_node->next = (list_node_t *)0;
    list->count--;
    return remove_node;
}
//链表删除任意节点
list_node_t * list_remove(list_t * list, list_node_t * node)
{
    if(node == list->first)//要删除的是第一个结点
    {
        list->first = node->next;
    }

    if(node == list->last)//要删除的是尾节点
    {
        list->last = node->pre;
    }

    if(node->pre)//如果前面有节点
    {
        node->pre->next = node->next;
    }

    if(node->next)//如果后面有节点
    {
        node->next->pre = node->pre;
    }

    node->pre = node->next = (list_node_t *)0;
    list->count--;
    return node;
}
