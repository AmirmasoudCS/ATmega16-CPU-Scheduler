#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

/* One timer tick is about 10 ms, so the quantum is about 100 ms. */
#define RR_QUANTUM_TICKS 10

static uint8_t quantum_left = RR_QUANTUM_TICKS;

void Policy_Init(void)
{
    quantum_left = RR_QUANTUM_TICKS;
}

void Policy_OnDispatch(void)
{
    quantum_left = RR_QUANTUM_TICKS;
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    return Queue_Dequeue(ready);
}

uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    (void)current;

    if (quantum_left > 0)
        quantum_left--;

    if (quantum_left > 0)
        return 0;

    quantum_left = RR_QUANTUM_TICKS;
    return !Queue_IsEmpty(ready);
}

const char *Policy_NameP(void)
{
    return PSTR("ROUND ROBIN Q:10");
}