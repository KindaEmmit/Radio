#ifndef taskDefs
#define taskDefs



#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
//#include <semphr.h>
#include <LiquidCrystal.h>

#include <Wire.h>
#include <TEA5767Radio.h>

#define configUSE_MUTEXES (1)

//radio creation
extern TEA5767Radio radio;



//states or mutex go here maybe
extern SemaphoreHandle_t mutex_for_data;


//these are to help with disabling in the power button task. 
//in taskHeaders we create tasks that return a TaskHandle_t, which we can then name and use to disable/delete tasks
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/00-TaskHandle
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/02-Task-control/07-vTaskSuspend <--vTaskSuspend
//extern TaskHandle_t displayHandle, tunerHandle, saveStateHandle, inputHandle;  <-- not needed because removed power

//may not need as we may or may not keep power button functionality^^


extern LiquidCrystal lcd;



#endif