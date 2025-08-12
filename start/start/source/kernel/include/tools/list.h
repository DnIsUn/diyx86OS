#ifndef LIST_H
#define LIST_H

//定义双向链表节点数据结构
typedef struct _list_node_t
{
    struct _list_node_t * pre;
    struct _list_node_t * next;
}list_node_t;

//链表节点初始化
static inline void list_node_init(list_node_t * node)
{
    node->pre = node->next = (list_node_t *)0;
}

//获取前一个节点
static inline list_node_t * list_node_pre(list_node_t * node)
{
    return node->pre;
}

//获取后一个节点
static inline list_node_t * list_node_next(list_node_t * node)
{
    return node->next;
}



//定义链表类型
typedef struct _list_t
{
    list_node_t * first;
    list_node_t * last;
    int count;
}list_t;

//链表初始化
void list_init(list_t * list);

//判断链表是否为空
static inline int list_is_empty(list_t * list)
{
    return list->count == 0;
}

//链表内节点数量
static inline int list_count(list_t * list)
{
    return list->count;
}

//取链表中第一个节点
static inline list_node_t * list_first(list_t * list)
{
    return list->first;
}
//取链表中最后一个节点
static inline list_node_t * list_last(list_t * list)
{
    return list->last;
}

//插入到链表头部
void list_insert_first(list_t * list, list_node_t * node);
//插入到链表尾部
void list_insert_last(list_t * list, list_node_t * node);

//链表头部删除
list_node_t * list_remove_first(list_t * list);
//链表删除任意节点
list_node_t * list_remove(list_t * list, list_node_t * node);


/********************o下面这两个宏是为了通过node地址求结构体地址p145**************************** */
#define offset_in_parent(parent_type, node_name) \
    ((uint32_t)&(((parent_type *)0)->node_name))

#define parent_addr(node, parent_type, node_name) \
    ((uint32_t)node - offset_in_parent(parent_type, node_name))

#define list_node_parent(node, parent_type, node_name) \
    ((parent_type *)(node ? parent_addr(node, parent_type, node_name) : 0))

/**************************************************** */
#endif
