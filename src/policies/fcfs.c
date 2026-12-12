#include "scheduling_policy.h"

#include <stddef.h>
#include <avr/pgmspace.h>

static void Init(void)
{
}

static void OnDispatch(void)
{
}

static ProcessControlBlock *SelectNext(ProcessQueue *ready)
{
    return Queue_Dequeue(ready);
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
    return PSTR("FCFS            ");
}

const PolicyOps policy_fcfs PROGMEM = {
    Init, OnDispatch, SelectNext, ShouldPreempt, NameP
};