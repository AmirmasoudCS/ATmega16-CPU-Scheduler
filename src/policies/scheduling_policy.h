#ifndef SCHEDULING_POLICY_H
#define SCHEDULING_POLICY_H

#include <stdint.h>
#include "../kernel/process.h"
#include "../kernel/queue.h"

/* Exactly one policy .c file is linked in (see POLICY in the Makefile). */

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