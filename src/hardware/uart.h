#ifndef UART_H
#define UART_H

#include <stdint.h>

/* 9600 baud, 8N1, transmit only (TXD = PD1). */
void Uart_Init(void);

/* Start a new run in the log with the policy name (stored in flash). */
void Uart_LogHeader(const char *name_in_flash);

/* Send the timing averages of the current run. */
void Uart_LogReport(void);

/* Log who owns the next tick: '1'..'3', or '.' for idle. */
void Uart_LogSlot(uint8_t pid);

#endif