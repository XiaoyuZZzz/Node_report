#include "node_report.h"

#include "stdio.h"

static uint32_t tick;

struct node_report_t status_node;
struct vtimer status_vtimer;

static struct node_report_t report_buf[10];
static uint8_t report_buf_index;

void node_report_test_tick(void)
{
    tick++;
}

uint8_t get_tick_to_status(void)
{
    return ((tick % 1000) == 0);
}

void node_report_callback(void)
{
    printf("time out report\r\n");
}

void node_report_init(void)
{
    NODE_REPORT_INIT(status_node,
                     status_vtimer,
                     NORMAL_REPORT,
                     0,
                     1000,
                     get_tick_to_status,
                     node_report_callback);

    report_buf[report_buf_index++] = status_node;
}

void node_report_poll(void)
{
    for (uint8_t i = 0; i < report_buf_index; i++)
    {
        if (vtimer_expire(report_buf[i]._vtimer) && report_buf[i].report_flag())
        {
            report_buf[i].report_callback();
            vtimer_update(report_buf[i]._vtimer);
        }
    }
}