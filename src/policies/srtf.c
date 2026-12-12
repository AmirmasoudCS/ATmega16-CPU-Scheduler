#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

static uint16_t RemainingKey(const ProcessControlBlock *p)
{
    return p->burst_run < p->burst_ticks ? p->burst_ticks - p->burst_run : 0;
}

void Policy_Init(void)
{
}

void Policy_OnDispatch(void)
{
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, RemainingKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    const ProcessControlBlock *best = Queue_FindMin(ready, RemainingKey);

    /* Strictly better only, so equal tasks do not keep swapping. */
    return best != NULL && RemainingKey(best) < RemainingKey(current);
}

const char *Policy_NameP(void)
{
    return PSTR("SRTF            ");
}