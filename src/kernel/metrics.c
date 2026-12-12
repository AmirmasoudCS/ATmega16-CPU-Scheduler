#include "metrics.h"

#include <avr/interrupt.h>
#include <avr/io.h>

typedef struct
{
    uint16_t arrival;
    uint8_t started;
    uint16_t jobs;
    uint32_t waiting;
    uint32_t turnaround;
    uint32_t response;
    uint16_t first_run;
} Record;

/* All tasks arrive at tick 0, so starting from zero is correct. */
static Record records[METRICS_TASKS];

static Record *Find(uint8_t pid)
{
    return (pid >= 1 && pid <= METRICS_TASKS) ? &records[pid - 1] : 0;
}

void Metrics_OnArrive(uint8_t pid, uint16_t tick)
{
    Record *r = Find(pid);

    if (r)
    {
        r->arrival = tick;
        r->started = 0;
    }
}

void Metrics_OnDispatch(uint8_t pid, uint16_t tick)
{
    Record *r = Find(pid);

    /* Only the first dispatch of a burst counts as its response. */
    if (r && !r->started)
    {
        r->started = 1;
        r->first_run = (uint16_t)(tick - r->arrival);
    }
}

void Metrics_OnComplete(uint8_t pid, uint16_t tick, uint16_t run_ticks)
{
    Record *r = Find(pid);

    if (!r)
        return;

    uint16_t turnaround = (uint16_t)(tick - r->arrival);

    r->jobs++;
    r->response += r->first_run;
    r->turnaround += turnaround;

    if (turnaround > run_ticks)
        r->waiting += turnaround - run_ticks;
}

void Metrics_Get(uint8_t pid, Metrics *out)
{
    static Record copy;     /* static: keeps it off small task stacks */
    Record *r = Find(pid);

    uint8_t sreg = SREG;
    cli();

    if (r)
        copy = *r;
    else
        copy.jobs = copy.waiting = copy.turnaround = copy.response = 0;

    SREG = sreg;

    uint16_t jobs = copy.jobs ? copy.jobs : 1;

    out->waiting = (uint16_t)(copy.waiting / jobs);
    out->turnaround = (uint16_t)(copy.turnaround / jobs);
    out->response = (uint16_t)(copy.response / jobs);
}