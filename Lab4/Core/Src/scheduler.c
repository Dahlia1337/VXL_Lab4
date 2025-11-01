/*
 * scheduler.c
 *
 *  Created on: Oct 30, 2025
 *      Author: hi
 */

#include "scheduler.h"

sTask SCH_tasks_G[SCH_MAX_TASKS];

unsigned char current_index_task = 0;

void SCH_Init(){
	current_index_task = 0;
}

void SCH_Update(){
	if (current_index_task == 0) {
		return;
	}

	if (SCH_tasks_G[0].RunMe == 0){
		if (SCH_tasks_G[0].Delay > 0) {
			SCH_tasks_G[0].Delay--;
		}

		if (SCH_tasks_G[0].Delay == 0) {
			SCH_tasks_G[0].RunMe = 1;
		}
	}
}

unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int DELAY, unsigned int PERIOD){
	if (current_index_task == SCH_MAX_TASKS){
		return SCH_MAX_TASKS;
	}

	uint32_t delay_ticks = DELAY / TIME_CYCLE;
	uint32_t period_ticks = PERIOD / TIME_CYCLE;
	unsigned char index = 0;

	while (index < current_index_task && delay_ticks >= SCH_tasks_G[index].Delay) {
		delay_ticks -= SCH_tasks_G[index].Delay;
		index++;
	}

	for (unsigned char tmp_index = current_index_task; tmp_index > index; tmp_index--){
		SCH_tasks_G[tmp_index] = SCH_tasks_G[tmp_index - 1];
	}

	SCH_tasks_G[index].pTask = pFunction;
	SCH_tasks_G[index].Delay = delay_ticks;
	SCH_tasks_G[index].Period = period_ticks;
	SCH_tasks_G[index].RunMe = 0;

	current_index_task++;

	if (index < current_index_task - 1) {
		SCH_tasks_G[index + 1].Delay -= delay_ticks;
	}

	return index;
}

void SCH_Dispatch_Tasks(void){
	if (SCH_tasks_G[0].RunMe > 0){
		(*SCH_tasks_G[0].pTask)();
		void (*pTask_temp)() = SCH_tasks_G[0].pTask;
		uint32_t period_temp = SCH_tasks_G[0].Period;
		SCH_Delete_Task(0);
		if (period_temp > 0) {
			SCH_Add_Task(pTask_temp, period_temp * TIME_CYCLE, period_temp * TIME_CYCLE);
		}
	}
}

uint8_t SCH_Delete_Task(unsigned char TASK_INDEX){
	if (current_index_task <= 0){
		return 0;
	}
	if (TASK_INDEX >= current_index_task){
		return 0;
	}

	if (TASK_INDEX < current_index_task - 1) {
		SCH_tasks_G[TASK_INDEX + 1].Delay += SCH_tasks_G[TASK_INDEX].Delay;
	}

	for (unsigned char index = TASK_INDEX; index < current_index_task - 1; index++){
		SCH_tasks_G[index] = SCH_tasks_G[index + 1];
	}

	current_index_task--;

	SCH_tasks_G[current_index_task].pTask = 0;
	SCH_tasks_G[current_index_task].Delay = 0;
	SCH_tasks_G[current_index_task].Period = 0;
	SCH_tasks_G[current_index_task].RunMe = 0;

	return 1;
}
