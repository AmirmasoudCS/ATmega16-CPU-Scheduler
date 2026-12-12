#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

static uint16_t RemainingKey(const ProcessControlBlock *p)
{
    return p->burst_run < p->burst_ticks ? p->burst_ticks - p->burst_run : 0;
}

static void Init(void)
{
}

static void OnDispatch(void)
{
}

static ProcessControlBlock *SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, RemainingKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

static uint8_t ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    const ProcessControlBlock *best = Queue_FindMin(ready, RemainingKey);

    /* Strictly better only, so equal tasks do not keep swapping. */
    return best != NULL && RemainingKey(best) < RemainingKey(current);
}

static const char *NameP(void)
{
    return PSTR("SRTF            ");
}

const PolicyOps policy_srtf PROGMEM = {
    Init, OnDispatch, SelectNext, ShouldPreempt, NameP
};