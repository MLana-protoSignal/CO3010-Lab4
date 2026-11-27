#include "app_tasks.h"
#include "main.h"
#include "scheduler.h"
#include <stdio.h>

void Task_Print_Time_10ms(void)
{
    printf("get_time = %lu ms\r\n", (unsigned long)get_time());
}

void Task_LED1_500ms(void)
{
    HAL_GPIO_TogglePin(GPIOA, led1_Pin);
    printf("LED1 toggle | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_LED2_1000ms(void)
{
    HAL_GPIO_TogglePin(GPIOA, led2_Pin);
    printf("LED2 toggle | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_LED3_1500ms(void)
{
    HAL_GPIO_TogglePin(GPIOA, led3_Pin);
    printf("LED3 toggle | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_LED4_2000ms(void)
{
    HAL_GPIO_TogglePin(GPIOA, led4_Pin);
    printf("LED4 toggle | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_LED5_2500ms(void)
{
    HAL_GPIO_TogglePin(GPIOA, led5_Pin);
    printf("LED5 toggle | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_Timeout_700ms(void)
{
    printf("One-shot 700 ms timeout | time = %lu ms\r\n",
           (unsigned long)get_time());
}


void Task_Timeout_1700ms(void)
{
    printf("One-shot 1700 ms timeout | time = %lu ms\r\n",
           (unsigned long)get_time());
}

void Task_Delete_Demo(void)
{
    printf("ERROR: deleted task should not execute!\r\n");
}

HAL_StatusTypeDef AppTasks_Init(void)
{
    uint32_t deleteTaskId;

    /* Demonstration: periodic callback every 10 ms. */
    if (SCH_Add_Task(Task_Print_Time_10ms, 1U, 1U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    /* Problem 4: five periodic LED tasks. */
    if (SCH_Add_Task(Task_LED1_500ms, 50U, 50U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Add_Task(Task_LED2_1000ms, 100U, 100U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Add_Task(Task_LED3_1500ms, 150U, 150U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Add_Task(Task_LED4_2000ms, 200U, 200U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Add_Task(Task_LED5_2500ms, 250U, 250U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    /* Demonstration: multiple one-shot timeouts coexist with periodic tasks. */
    if (SCH_Add_Task(Task_Timeout_700ms, 70U, 0U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Add_Task(Task_Timeout_1700ms, 170U, 0U) == SCH_NO_TASK_ID)
        return HAL_ERROR;

    /* Demonstration of SCH_Delete_Task(): remove before it becomes due. */
    deleteTaskId = SCH_Add_Task(Task_Delete_Demo, 90U, 0U);
    if (deleteTaskId == SCH_NO_TASK_ID)
        return HAL_ERROR;

    if (SCH_Delete_Task(deleteTaskId) == 0U)
        return HAL_ERROR;

    printf("Delete demonstration: task ID %lu removed\r\n",
           (unsigned long)deleteTaskId);

    return HAL_OK;
}
