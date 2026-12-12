#include "uart.h"

#include <avr/io.h>
#include <avr/pgmspace.h>

#include "../kernel/metrics.h"

#define UBRR_VALUE ((F_CPU / (16UL * 9600UL)) - 1)
#define SLOTS_PER_LINE 50

static uint8_t column = 0;

void Uart_Init(void)
{
    UBRRH = (uint8_t)(UBRR_VALUE >> 8);
    UBRRL = (uint8_t)UBRR_VALUE;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    UCSRB = (1 << TXEN);
}


/* Waits at most about 2 ms, well inside one 10 ms tick. */
static void Send(char c)
{
    while (!(UCSRA & (1 << UDRE)))
    {
    }

    UDR = c;
}

void Uart_LogSlot(uint8_t pid)
{
    Send(pid <= 3 ? (char)('0' + pid) : '.');

    if (++column >= SLOTS_PER_LINE)
    {
        column = 0;
        Send('\r');
        Send('\n');
    }
}

/* Sent as "#NAME;" so the plotting script can label each run. */
void Uart_LogHeader(const char *name_in_flash)
{
    char c;

    Send('\r');
    Send('\n');
    Send('#');

    while ((c = (char)pgm_read_byte(name_in_flash++)) != '\0')
        Send(c);

    Send(';');
}

static void SendNumber(uint16_t value)
{
    uint16_t divisor = 10000;

    while (divisor > 1 && value < divisor)
        divisor /= 10;

    for (; divisor > 0; divisor /= 10)
        Send((char)('0' + (value / divisor) % 10));
}

/* "@w,t,r,w,t,r,w,t,r;" : waiting, turnaround, response of tasks 1..3. */
void Uart_LogReport(void)
{
    static Metrics m;       /* static: saves stack inside the interrupt */

    Send('\r');
    Send('\n');
    Send('@');

    for (uint8_t pid = 1; pid <= METRICS_TASKS; pid++)
    {
        Metrics_Get(pid, &m);
        SendNumber(m.waiting);
        Send(',');
        SendNumber(m.turnaround);
        Send(',');
        SendNumber(m.response);
        Send(pid < METRICS_TASKS ? ',' : ';');
    }
}