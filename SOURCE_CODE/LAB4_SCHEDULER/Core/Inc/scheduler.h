/*
 * scheduler.h
 *
 *  Created on: Oct 30, 2025
 *      Author: DuongDepTrai
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>


typedef struct {
	 void (*pTask)(void); //pointer point to func of task
	 uint32_t Delay; // Time delay before run task
	 uint32_t Period; // Tick numbers
	 uint8_t RunMe; // ready flag (1 = ready)
	 uint32_t TaskID; //ID delete Task
} sTask;

#define SCH_MAX_TASKS 10 // define max task system can manage

//============ Declare functions ========//

// Initialize the scheduler
void SCH_Init(void);

//Add Task
uint32_t SCH_Add_Task(void (*pFunction)(),uint32_t DELAY, uint32_t PERIOD);
//Update function
void SCH_Update(void);
// Dispatch function
void SCH_Dispatch_Tasks(void);
// Delete Task
uint8_t SCH_Delete_Task(uint32_t TaskID);







#endif /* INC_SCHEDULER_H_ */
