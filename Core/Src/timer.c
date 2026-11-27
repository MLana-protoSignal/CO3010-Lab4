/*
 * timer.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Lenovo
 */


#include "timer.h"
#include "scheduler.h"

/* Start TIM2 interrupt */
HAL_StatusTypeDef Timer_Start(void)
{
    return HAL_TIM_Base_Start_IT(&htim2);
}

/* Stop TIM2 interrupt */
HAL_StatusTypeDef Timer_Stop(void)
{
    return HAL_TIM_Base_Stop_IT(&htim2);
}

/* Called every 10 ms */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2)
    {
        SCH_Update();
    }
}
