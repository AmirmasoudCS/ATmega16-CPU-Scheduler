#ifndef UART_H
#define UART_H

#include <stdint.h>

/* 9600 baud, 8N1, transmit only (TXD = PD1). */
void Uart_Init(void);

/* Log who owns the next tick: '1'..'3', or '.' for idle. */
void Uart_LogSlot(uint8_t pid);

#endif