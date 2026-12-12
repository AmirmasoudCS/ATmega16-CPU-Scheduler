#include "scheduling_policy.h"
#include "../hardware/uart.h"

#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/wdt.h>

#define SWITCH_BUTTON PD4
#define POLICY_COUNT  5
#define SWITCH_MAGIC  0x5C

static const PolicyOps *const table[POLICY_COUNT] PROGMEM = {
    &policy_rr, &policy_fcfs, &policy_sjf, &policy_srtf, &policy_priority
};

/* .noinit: these survive the restart. The inverted copy detects garbage. */
static uint8_t selected __attribute__((section(".noinit")));
static uint8_t selected_check __attribute__((section(".noinit")));
static uint8_t switched __attribute__((section(".noinit")));

static PolicyOps active;
static uint8_t history = 0;     /* last button samples, 1 = released */

void Policy_Init(void)
{
    if (selected >= POLICY_COUNT || (uint8_t)(selected_check ^ selected) != 0xFF)
    {
        selected = 0;           /* power-up default: Round Robin */
        selected_check = (uint8_t)~selected;
        switched = 0;
    }

    const PolicyOps *ops = (const PolicyOps *)pgm_read_word(&table[selected]);
    memcpy_P(&active, ops, sizeof active);

    DDRD &= (uint8_t)~(1 << SWITCH_BUTTON);
    PORTD |= (uint8_t)(1 << SWITCH_BUTTON);

    active.init();
}

uint8_t Policy_WasSwitched(void)
{
    uint8_t result = (switched == SWITCH_MAGIC);
    switched = 0;
    return result;
}

void Policy_PollButton(void)
{
    uint8_t released = (PIND >> SWITCH_BUTTON) & 1;
    history = (uint8_t)((history << 1) | released);

    /* Released, then held for two ticks: one debounced press. */
    if ((history & 0x07) != 0x04)
        return;

    selected = (uint8_t)((selected + 1) % POLICY_COUNT);
    selected_check = (uint8_t)~selected;
    switched = SWITCH_MAGIC;

    cli();
    Uart_LogReport();       /* results of the run that is ending */
    wdt_enable(WDTO_15MS);

    while (1)
    {
    }
}

void Policy_OnDispatch(void)
{
    active.on_dispatch();
}

ProcessControlBlock *Policy_SelectNext(ProcessQueue *ready)
{
    return active.select_next(ready);
}

uint8_t Policy_ShouldPreempt(const ProcessControlBlock *current,
                             ProcessQueue *ready)
{
    return active.should_preempt(current, ready);
}

const char *Policy_NameP(void)
{
    return active.name_p();
}