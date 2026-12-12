#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

static uint16_t BurstKey(const ProcessControlBlock *p)
{
    return p->burst_ticks;
}

void Policy_Init(void)
{
}

void Policy_OnDispatch(void)
{
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, BurstKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    (void)current;
    (void)ready;
    return 0;
}

const char *Policy_NameP(void)
{
    return PSTR("SJF             ");
}