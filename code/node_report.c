#include "node_report.h"

#include "stdio.h"

#include "list.h"

LIST(node_report_list);

/**
 * @function:   node_report_list_init
 * @brief:      节点上报列表初始化
 */
void node_report_list_init(void)
{
    list_init(node_report_list);
}

/**
 * @function:   node_report_list_add
 * @breif:      节点上报列表添加
 */
void node_report_list_add(struct node_report_t *node, struct vtimer *_vtimer, node_type type, uint32_t indx, uint32_t timeout, uint8_t (*report_flag_fn)(void), void (*callback)(void))
{
    node->_vtimer = _vtimer;
    node->node_report_type = type;
    node->report_flag = report_flag_fn;
    node->node_index = indx;
    vtimer_set(node->_vtimer, timeout);
    node->report_callback = callback;

    list_add(node_report_list, node);
}

/**
 * @function:   node_report_list_poll
 * @breif:      节点上报列表轮询
 * @note:       取决于标志位什么时候改变
 */
void node_report_list_poll(void)
{
    struct node_report_t *node = list_head(node_report_list);

    while (node)
    {
        if (vtimer_expire(node->_vtimer) && node->report_flag())
        {
            node->report_callback();
            vtimer_update(node->_vtimer);
        }

        node = list_item_next(node);
    }
}

/**
 * @function：report_all_time_accept
 * @breif:      允许一直上报，就是定时报
 */

uint8_t report_all_time_accept(void)
{
    return 1;
}
