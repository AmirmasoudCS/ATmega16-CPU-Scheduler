#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

/* Lower number = higher priority. */
static uint16_t PriorityKey(const ProcessControlBlock *p)
{
    return p->priority;
}

void Policy_Init(void)
{
}

void Policy_OnDispatch(void)
{
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, PriorityKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    const ProcessControlBlock *best = Queue_FindMin(ready, PriorityKey);

    /* Strictly better only, so equal tasks do not keep swapping. */
    return best != NULL && PriorityKey(best) < PriorityKey(current);
}

const char *Policy_NameP(void)
{
    return PSTR("PRIORITY (PRE)  ");
}