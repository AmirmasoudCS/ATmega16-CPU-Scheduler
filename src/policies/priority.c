#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

/* Lower number = higher priority. */
static uint16_t PriorityKey(const ProcessControlBlock *p)
{
    return p->priority;
}

static void Init(void)
{
}

static void OnDispatch(void)
{
}

static ProcessControlBlock *SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, PriorityKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

static uint8_t ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    const ProcessControlBlock *best = Queue_FindMin(ready, PriorityKey);

    /* Strictly better only, so equal tasks do not keep swapping. */
    return best != NULL && PriorityKey(best) < PriorityKey(current);
}

static const char *NameP(void)
{
    return PSTR("PRIORITY (PRE)  ");
}

const PolicyOps policy_priority PROGMEM = {
    Init, OnDispatch, SelectNext, ShouldPreempt, NameP
};