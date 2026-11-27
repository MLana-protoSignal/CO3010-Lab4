/*
 * scheduler.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Lenovo
 */
#include "scheduler.h"
#include <stddef.h>

#define SCH_INVALID_INDEX  ((uint8_t)0xFFU)
#define SCH_STATE_FREE     0U
#define SCH_STATE_QUEUED   1U
#define SCH_STATE_RUNNING  2U

typedef struct
{
    void (*pTask)(void);
    uint32_t delay;       /* Delta delay in 10 ms ticks */
    uint32_t period;      /* 0 = one-shot */
    uint32_t taskID;
    uint8_t next;
    uint8_t state;
} SCH_Task_t;

static SCH_Task_t taskList[SCH_MAX_TASKS];
static uint8_t queueHead = SCH_INVALID_INDEX;
static uint32_t nextTaskID = 1U;
static volatile uint32_t schedulerTicks = 0U;

static uint32_t SCH_EnterCritical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static void SCH_ExitCritical(uint32_t primask)
{
    if ((primask & 1U) == 0U)
    {
        __enable_irq();
    }
}

/* Insert by absolute deadline using a delta-time linked queue.
 * This O(n) operation is used only outside the timer ISR. */
static void SCH_InsertSorted(uint8_t index, uint32_t delay)
{
    uint8_t current = queueHead;
    uint8_t previous = SCH_INVALID_INDEX;
    uint32_t remaining = delay;

    while ((current != SCH_INVALID_INDEX) &&
           (remaining >= taskList[current].delay))
    {
        remaining -= taskList[current].delay;
        previous = current;
        current = taskList[current].next;
    }

    taskList[index].delay = remaining;
    taskList[index].next = current;

    if (current != SCH_INVALID_INDEX)
    {
        taskList[current].delay -= remaining;
    }

    if (previous == SCH_INVALID_INDEX)
    {
        queueHead = index;
    }
    else
    {
        taskList[previous].next = index;
    }

    taskList[index].state = SCH_STATE_QUEUED;
}

/* Remove a queued node while preserving later absolute deadlines. */
static uint8_t SCH_RemoveFromQueue(uint8_t index)
{
    uint8_t current = queueHead;
    uint8_t previous = SCH_INVALID_INDEX;

    while ((current != SCH_INVALID_INDEX) && (current != index))
    {
        previous = current;
        current = taskList[current].next;
    }

    if (current == SCH_INVALID_INDEX)
    {
        return 0U;
    }

    if (taskList[current].next != SCH_INVALID_INDEX)
    {
        uint8_t next = taskList[current].next;
        taskList[next].delay += taskList[current].delay;
    }

    if (previous == SCH_INVALID_INDEX)
    {
        queueHead = taskList[current].next;
    }
    else
    {
        taskList[previous].next = taskList[current].next;
    }

    taskList[current].next = SCH_INVALID_INDEX;
    return 1U;
}

void SCH_Init(void)
{
    uint32_t key = SCH_EnterCritical();

    for (uint8_t i = 0U; i < SCH_MAX_TASKS; i++)
    {
        taskList[i].pTask = NULL;
        taskList[i].delay = 0U;
        taskList[i].period = 0U;
        taskList[i].taskID = SCH_NO_TASK_ID;
        taskList[i].next = SCH_INVALID_INDEX;
        taskList[i].state = SCH_STATE_FREE;
    }

    queueHead = SCH_INVALID_INDEX;
    nextTaskID = 1U;
    schedulerTicks = 0U;

    SCH_ExitCritical(key);
}

/* Called from TIM2 interrupt every 10 ms.
 * O(1): update the tick and decrement only the queue head.
 * No traversal, callback or UART output is performed here. */
void SCH_Update(void)
{
    schedulerTicks++;

    if ((queueHead != SCH_INVALID_INDEX) &&
        (taskList[queueHead].delay > 0U))
    {
        taskList[queueHead].delay--;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(void),
                      uint32_t DELAY,
                      uint32_t PERIOD)
{
    uint8_t index;
    uint32_t id;
    uint32_t key;

    if (pFunction == NULL)
    {
        return SCH_NO_TASK_ID;
    }

    key = SCH_EnterCritical();

    for (index = 0U; index < SCH_MAX_TASKS; index++)
    {
        if (taskList[index].state == SCH_STATE_FREE)
        {
            break;
        }
    }

    if (index >= SCH_MAX_TASKS)
    {
        SCH_ExitCritical(key);
        return SCH_NO_TASK_ID;
    }

    id = nextTaskID++;
    if (nextTaskID == SCH_NO_TASK_ID)
    {
        nextTaskID = 1U;
    }

    taskList[index].pTask = pFunction;
    taskList[index].period = PERIOD;
    taskList[index].taskID = id;

    SCH_InsertSorted(index, DELAY);

    SCH_ExitCritical(key);
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint8_t index;
    uint32_t key;

    if (taskID == SCH_NO_TASK_ID)
    {
        return 0U;
    }

    key = SCH_EnterCritical();

    for (index = 0U; index < SCH_MAX_TASKS; index++)
    {
        if ((taskList[index].state != SCH_STATE_FREE) &&
            (taskList[index].taskID == taskID))
        {
            break;
        }
    }

    if ((index >= SCH_MAX_TASKS) ||
        (taskList[index].state != SCH_STATE_QUEUED) ||
        (SCH_RemoveFromQueue(index) == 0U))
    {
        SCH_ExitCritical(key);
        return 0U;
    }

    taskList[index].pTask = NULL;
    taskList[index].delay = 0U;
    taskList[index].period = 0U;
    taskList[index].taskID = SCH_NO_TASK_ID;
    taskList[index].next = SCH_INVALID_INDEX;
    taskList[index].state = SCH_STATE_FREE;

    SCH_ExitCritical(key);
    return 1U;
}

void SCH_Dispatch_Tasks(void)
{
    for (;;)
    {
        uint8_t index;
        void (*callback)(void);
        uint32_t period;
        uint32_t dueTick;
        uint32_t key;

        key = SCH_EnterCritical();

        if ((queueHead == SCH_INVALID_INDEX) ||
            (taskList[queueHead].delay != 0U))
        {
            SCH_ExitCritical(key);
            break;
        }

        index = queueHead;
        queueHead = taskList[index].next;
        taskList[index].next = SCH_INVALID_INDEX;
        taskList[index].state = SCH_STATE_RUNNING;

        callback = taskList[index].pTask;
        period = taskList[index].period;
        dueTick = schedulerTicks;

        SCH_ExitCritical(key);

        /* Run callbacks in the main loop, never in interrupt context. */
        if (callback != NULL)
        {
            callback();
        }

        key = SCH_EnterCritical();

        if (taskList[index].state == SCH_STATE_RUNNING)
        {
            if (period == 0U)
            {
                taskList[index].pTask = NULL;
                taskList[index].delay = 0U;
                taskList[index].period = 0U;
                taskList[index].taskID = SCH_NO_TASK_ID;
                taskList[index].state = SCH_STATE_FREE;
            }
            else
            {
                uint32_t elapsed = schedulerTicks - dueTick;
                uint32_t nextDelay =
                    (elapsed < period) ? (period - elapsed) : 0U;

                /* Keep periodic deadlines anchored to the prior deadline. */
                SCH_InsertSorted(index, nextDelay);
            }
        }

        SCH_ExitCritical(key);
    }
}

uint32_t get_time(void)
{
    uint32_t ticks;
    uint32_t key = SCH_EnterCritical();

    ticks = schedulerTicks;

    SCH_ExitCritical(key);
    return ticks * 10U;
}


