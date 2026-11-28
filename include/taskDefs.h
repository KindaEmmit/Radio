#ifndef taskDefs
#define taskDefs



#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
//#include <semphr.h>
#include <LiquidCrystal.h>

#include <Wire.h>
#include <TEA5767Radio.h>

#define configUSE_MUTEXES 1


//Task Priority
#define PRIORITY_HIGH  3
#define PRIORITY_MID  2
#define PRIORITY_LOW  1


//button digital connection pins
//#define PowerButtonDigital 9
#define JumpButtonDigital  7
#define SaveButtonDigital  8


//Pins, lots of pins
#define TUNER_KNOB_PIN  A0
#define VOLUME_KNOB_PIN  A2

//LCD screen attached to A4 and A5


//FM values (min and max in .1 MHz) (United States  88.0 MHz to 108.0 MHz)
#define FM_LOW  880
#define FM_HIGH  1080


//shared data to be put in semaphor/mutex
extern volatile int freqValue;
extern volatile bool radioOnOff;
extern volatile int favoriteStation;
extern volatile bool goFavoriteStation;


//radio creation
extern TEA5767Radio radio;



//states or mutex go here maybe
extern SemaphoreHandle_t mutex_for_data;
//extern SemaphoreHandle_t mutex_for_i2c;


//these are to help with disabling in the power button task. 
//in taskHeaders we create tasks that return a TaskHandle_t, which we can then name and use to disable/delete tasks
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/00-TaskHandle
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/02-Task-control/07-vTaskSuspend <--vTaskSuspend
//extern TaskHandle_t displayHandle, tunerHandle, saveStateHandle, inputHandle;  <-- not needed because removed power

//may not need as we may or may not keep power button functionality^^


extern LiquidCrystal lcd;



#endif