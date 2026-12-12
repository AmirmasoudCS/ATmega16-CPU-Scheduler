#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

static uint16_t BurstKey(const ProcessControlBlock *p)
{
    return p->burst_ticks;
}

static void Init(void)
{
}

static void OnDispatch(void)
{
}

static ProcessControlBlock *SelectNext(ProcessQueue *ready)
{
    ProcessControlBlock *best = Queue_FindMin(ready, BurstKey);

    if (best != NULL)
        Queue_Remove(ready, best);

    return best;
}

static uint8_t ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    (void)current;
    (void)ready;
    return 0;
}

static const char *NameP(void)
{
    return PSTR("SJF             ");
}

const PolicyOps policy_sjf PROGMEM = {
    Init, OnDispatch, SelectNext, ShouldPreempt, NameP
};