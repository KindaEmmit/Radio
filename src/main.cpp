/*
 * main.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <Wire.h>
#include "taskHeaders.h"
#include "taskDefs.h"


//semaphore creation in main
SemaphoreHandle_t mutex_for_data;
SemaphoreHandle_t mutex_for_i2c;

void setup() {
    Serial.begin(115200); //cntrl + , to find IntelliSense engine defualt -> parser to turn off error message.
    Wire.begin();
    lcd.begin(16,2);
    ds3502.begin();
    pinMode(POWER_BUTTON_PIN, INPUT_PULLUP);



    //mutex(s)
    mutex_for_data = xSemaphoreCreateMutex();
    mutex_for_i2c = xSemaphoreCreateMutex();

    /* TODO */
    
    //set five LED pins to OUTPUT 
    //pinMode(WING_LIGHT_LED, OUTPUT);
    

    //and the three button pins to INPUT_PULLUP
    //pinMode(GEAR_BUTTON, INPUT_PULLUP);
    
    
    
    
    
    //Tasks
    xTaskCreate(PowerButtonTask, "PowerT", 256, NULL, PRIORITY_HIGH, NULL);             //may need to swap from 256 to larger or smaller number.
    xTaskCreate(VolumeControlTask, "VolumeT", 256, NULL, PRIORITY_MID, NULL);          //tasks priorty higher # = higher piority? (I thought it was the other way around)
    xTaskCreate(TunerControlTask, "TunerT", 256, NULL, PRIORITY_MID, NULL);
    xTaskCreate(InputSamplingTask, "InputT", 256, NULL, PRIORITY_MID, NULL);
    xTaskCreate(DisplayTask, "DisplayT", 256, NULL, PRIORITY_LOW, NULL);
    
    

   

    //start teh awersome scheduler
    vTaskStartScheduler();
}

void loop() {
   
}
