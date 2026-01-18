#ifndef NODE_REPORT_IF_H
#define NODE_REPORT_IF_H

#include "node_report.h"

/**链表方式 */
void node_report_list_init(void);
void node_report_list_add(struct node_report_t *node, struct vtimer *_vtimer, node_type type, uint32_t indx, uint32_t timeout, uint8_t (*report_flag_fn)(void), void (*callback)(void));
void node_report_list_poll(void);

uint8_t report_all_time_accept(void);
#endif