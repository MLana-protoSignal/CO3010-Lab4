/*
 * app_tasks.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Lenovo
 */


#ifndef __APP_TASKS_H
#define __APP_TASKS_H

#include "main.h"
#include <stdint.h>

/* Five LED tasks */
void Task_Print_Time_10ms(void);
void Task_LED1_500ms(void);
void Task_LED2_1000ms(void);
void Task_LED3_1500ms(void);
void Task_LED4_2000ms(void);
void Task_LED5_2500ms(void);

void Task_Timeout_700ms(void);
void Task_Timeout_1200ms(void);
void Task_Timeout_1700ms(void);
void Task_Delete_Demo(void);
#endif

