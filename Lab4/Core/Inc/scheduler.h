/*
 * scheduler.h
 *
 *  Created on: Oct 30, 2025
 *      Author: hi
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include "main.h"

typedef struct {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t RunMe;
} sTask;

#define SCH_MAX_TASKS	40
#define TIME_CYCLE		10

extern unsigned char Error_code_G;

void 			SCH_Init(void);
unsigned char 	SCH_Add_Task(void (*pFunction)(), unsigned int DELAY, unsigned int PERIOD);
void 			SCH_Update(void);
void 			SCH_Dispatch_Tasks(void);
unsigned char 	SCH_Delete_Task(unsigned char TASK_INDEX);

#endif /* INC_SCHEDULER_H_ */
