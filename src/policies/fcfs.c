#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

void Policy_Init(void)
{
}

void Policy_OnDispatch(void)
{
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    return Queue_Dequeue(ready);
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
    return PSTR("FCFS            ");
}