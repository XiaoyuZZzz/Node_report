#ifndef NODE_REPORT_H
#define NODE_REPORT_H

#include "vtimer.h"

typedef enum
{
    NORMAL_REPORT,
    CHANGE_NODE_REPORT,
    NODE_TIMEOUT_REPORT
} node_type;

struct node_report_t
{
    /* 发送消息类型 */
    node_type node_report_type;
    /* 消息重发次数 */
    uint16_t node_report_num;
    /** 消息索引 */
    uint32_t node_index;
    /* 定时器 */
    struct vtimer *_vtimer;
    /* 消息发送条件是否满足 */
    uint8_t (*report_flag)(void);

    /* 发送消息执行的回调函数*/
    void (*report_callback)(void);
};

/**
 * @brief:      正常上报消息初始化
 */

#define NODE_REPORT_INIT(node, timer, type, index, report_time, report_flag_fn, report_fn) \
    do                                                                                     \
    {                                                                                      \
        node._vtimer = &timer;                                                             \
        node.node_report_type = type;                                                      \
        node.report_flag = report_flag_fn;                                                 \
        node.node_index = index;                                                           \
        vtimer_set(node._vtimer, report_time);                                             \
        node.report_callback = report_fn;                                                  \
    } while (0)

#endif