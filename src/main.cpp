/*
 * main.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <taskHeaders.h>
#include <taskDefs.h>

//other inclusions that are more specific to other tasks, not exactly main
#include <semphr.h>                     //
#include <Wire.h>                       //
#include <LiquidCrystal.h>              //display
#include <Adafruit_DS3502.h>            //

void setup() {
    Serial.begin(115200); //cntrl + , to find IntelliSense engine defualt -> parser to turn off error message.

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
