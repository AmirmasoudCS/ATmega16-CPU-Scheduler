#ifndef SCHEDULING_POLICY_H
#define SCHEDULING_POLICY_H

#include <stdint.h>
#include "../kernel/process.h"
#include "../kernel/queue.h"

/* Every policy provides one of these tables, stored in flash. */
typedef struct
{
    void (*init)(void);
    void (*on_dispatch)(void);
    ProcessControlBlock *(*select_next)(ProcessQueue *ready);
    uint8_t (*should_preempt)(const ProcessControlBlock *current,
                              ProcessQueue *ready);
    const char *(*name_p)(void);
} PolicyOps;

extern const PolicyOps policy_rr, policy_fcfs, policy_sjf,
                       policy_srtf, policy_priority;

/* The functions below forward to the policy that is currently selected. */

/* Returns 1 once if the last restart was a button-requested switch. */
uint8_t Policy_WasSwitched(void);

/* Call once per tick: a press on PD4 restarts with the next policy. */
void Policy_PollButton(void);

void Policy_Init(void);

/* Called every time the scheduler picks a process. */
void Policy_OnDispatch(void);

/* Remove and return the next process to run, or NULL if none is ready. */
ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready);

/* Called once per tick for a running task. Return 1 to preempt it. */
uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready);

/* 16-character name stored in flash, for the LCD. */
const char *Policy_NameP(void);

#endif