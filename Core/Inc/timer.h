/*
 * timer.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Lenovo
 */

#ifndef TIMER_H
#define TIMER_H

#include "main.h"

/* htim2 is defined by CubeMX in main.c */
extern TIM_HandleTypeDef htim2;

/* Start and stop TIM2 interrupt */
HAL_StatusTypeDef Timer_Start(void);
HAL_StatusTypeDef Timer_Stop(void);

#endif /* TIMER_H */

