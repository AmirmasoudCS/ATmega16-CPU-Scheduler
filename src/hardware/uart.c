#include "uart.h"

#include <avr/io.h>
#include <avr/pgmspace.h>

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