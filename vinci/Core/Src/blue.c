#include "blue.h"
#include <stdio.h>
#include <string.h>

CarMode car_mode = MODE_MANUAL;

/* USART1 中断只收字节，主循环按收到的顺序解析指令和摇杆帧。 */

#define RX_SIZE 128U
static volatile uint8_t rx_buf[RX_SIZE];
static volatile uint8_t rx_head;
static volatile uint8_t rx_tail;

void bt_feed(uint8_t bit)
{
    uint8_t next = (rx_head + 1U) % RX_SIZE;
    if (next != rx_tail)
    {
        rx_buf[rx_head] = bit;
        rx_head = next;
    }
}

static bool parse_joystick(const char *buf, work_state *work)
{
    work_state data;
    int used = 0;

    if (sscanf(buf, "[joystick,%4d,%4d,%4d,%4d]%n",
               &data.side, &data.up_down, &data.goz_up_down, &data.goz_side,
               &used) != 4 || used == 0 || buf[used] != '\0')
    {
        return false;
    }

    *work = data;
    return true;
}

bool get_bit(work_state *work)
{
    static char buf[BIT_MAX];
    static uint8_t len;

    while (rx_tail != rx_head)
    {
        char ch = (char)rx_buf[rx_tail];
        rx_tail = (rx_tail + 1U) % RX_SIZE;

        if (ch == '\r' || ch == '\n' || ch == '\0' || (len == 0 && ch == ' '))
        {
            len = 0;
            continue;
        }
        /* 摇杆数值传到一半被模式指令打断时，优先解析新指令。 */
        if (ch == '[' || (len >= sizeof("[joystick,") - 1 && buf[0] == '['
                          && (ch == 's' || ch == 'e')))
        {
            len = 0;
        }
        if (len >= BIT_MAX - 1)
        {
            if (ch == ']') len = 0;
            continue;
        }
        buf[len++] = ch;

        /* 裸指令不需要回车，也兼容 [start] 和 [end]。 */
        if (ch != ']' && !(buf[0] == 's' && len == 5)
                      && !(buf[0] == 'e' && len == 3))
        {
            continue;
        }
        buf[len] = '\0';
        len = 0;

        if (strcmp(buf, "start") == 0 || strcmp(buf, "[start]") == 0)
        {
            car_mode = MODE_TRACK;
            *work = (work_state){0};  // 清除上一次遥控指令
            return true;
        }
        if (strcmp(buf, "end") == 0 || strcmp(buf, "[end]") == 0)
        {
            car_mode = MODE_MANUAL;
            *work = (work_state){0};  // 等同于收到 [joystick,0,0,0,0]
            return true;
        }
        if (car_mode == MODE_MANUAL && parse_joystick(buf, work))
        {
            return true;
        }
    }
    return false;
}
