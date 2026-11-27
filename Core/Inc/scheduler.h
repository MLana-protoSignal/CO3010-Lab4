/*
 * scheduler.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Lenovo
 */

#ifndef __SCHEDULER_H
#define __SCHEDULER_H

#include "main.h"
#include "stm32f1xx_hal.h"
#include <stdint.h>

#define SCH_MAX_TASKS 16U
#define SCH_NO_TASK_ID 0U

typedef void (*SCH_TaskFunction)(void);

void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);

uint32_t SCH_Add_Task(SCH_TaskFunction pFunction,
                      uint32_t DELAY,
                      uint32_t PERIOD);

uint8_t SCH_Delete_Task(uint32_t taskID);

/* Returns elapsed time in milliseconds, resolution 10 ms. */
uint32_t get_time(void);

#endif /* __SCHEDULER_H */
