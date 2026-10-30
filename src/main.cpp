/*
 * main.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <taskHeaders.h>

void setup() {
    Serial.begin(115200); //cntrl + , to find IntelliSense engine defualt -> parser to turn off error message.

    /* TODO */
    
    //set five LED pins to OUTPUT 
    //pinMode(WING_LIGHT_LED, OUTPUT);
    

    //and the three button pins to INPUT_PULLUP
    //pinMode(GEAR_BUTTON, INPUT_PULLUP);
    
    
    
    
    
    //Tasks
    xTaskCreate(PowerButtonTask, "PowerT", 128, NULL, 0, NULL);
    xTaskCreate(VolumeControlTask, "VolumeT", 128, NULL, 1, NULL);
    xTaskCreate(TunerControlTask, "TunerT", 128, NULL, 1, NULL);
    xTaskCreate(InputSamplingTask, "InputT", 128, NULL, 1, NULL);
    xTaskCreate(DisplayTask, "DisplayT", 128, NULL, 1, NULL);
    
    

   

    //start teh awersome scheduler
    vTaskStartScheduler();
}

void loop() {
   
}
