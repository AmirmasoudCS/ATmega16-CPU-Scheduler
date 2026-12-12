#ifndef METRICS_H
#define METRICS_H

#include <stdint.h>

/* Application tasks are pid 1..3. Other pids (idle) are ignored. */
#define METRICS_TASKS 3

/* Averages over all completed bursts, in ticks. */
typedef struct
{
    uint16_t waiting;
    uint16_t turnaround;
    uint16_t response;
} Metrics;

/* Call these with interrupts disabled. */
void Metrics_OnArrive(uint8_t pid, uint16_t tick);
void Metrics_OnDispatch(uint8_t pid, uint16_t tick);
void Metrics_OnComplete(uint8_t pid, uint16_t tick, uint16_t run_ticks);

/* Safe to call from a task. */
void Metrics_Get(uint8_t pid, Metrics *out);

#endif