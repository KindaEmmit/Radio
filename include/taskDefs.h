#ifndef taskDefs
#define taskDefs



#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <LiquidCrystal.h>
#include <Adafruit_DS3502.h>

#include <Wire.h>
#include <TEA5767Radio.h>

//Task Priority
#define PRIORITY_HIGH  3
#define PRIORITY_MID  2
#define PRIORITY_LOW  1


//button digital connection pins
#define PowerButtonDigital  10
#define JumpButtonDigital  9
#define SaveButtonDigital  8


//Pins, lots of pins
#define TUNER_KNOB_PIN  A1
#define VOLUME_KNOB_PIN  A2
#define POWER_BUTTON_PIN  2
//LCD screen attached to A4 and A5


//FM values (min and max in .1 MHz) (United States  88.0 MHz to 108.0 MHz)
#define FM_LOW  880
#define FM_HIGH  1080


//shared data to be put in semaphor/mutex
extern int freqValue;
extern int volumeValue;
extern bool radioOnOff;
extern int favoriteStation;
extern bool goFavoriteStation;


//radio creation
#define TEA5767Radio radio = TEA5767Radio();


//states or mutex go here maybe
extern SemaphoreHandle_t mutex_for_data;
extern SemaphoreHandle_t mutex_for_i2c;


//these are to help with disabling in the power button task. 
//in taskHeaders we create tasks that return a TaskHandle_t, which we can then name and use to disable/delete tasks
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/00-TaskHandle
//https://www.freertos.org/Documentation/02-Kernel/04-API-references/02-Task-control/07-vTaskSuspend <--vTaskSuspend
extern TaskHandle_t displayHandle, tunerHandle, volumeHandle, inputHandle;


extern LiquidCrystal lcd;
extern Adafruit_DS3502 ds3502;



#endif taskDefs