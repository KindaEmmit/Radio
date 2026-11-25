/*
 * main.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <Wire.h>
#include "taskHeaders.h"
#include "taskDefs.h"

Volatile int  freqValue   = 1000;
Volatile int  volumeValue = 4;
Volatile bool radioOnOff  = true;
Volatile int favoriteStation = 899;             //placeholder favorite station my cousin came up with
Volatile bool goFavoriteStation = false;


//semaphore creation in main
SemaphoreHandle_t mutex_for_data;
SemaphoreHandle_t mutex_for_i2c;


//DFR0063 shield wiring (4-bit mode): RS=8, E=9, D4 D5 D6 D7 = 4,5,6,7
/*
D0-3 can be ommitted, says Screen in 4bit mode
RS # where # is the pin connected to arduino RS
E # where # is the pin that dictates if strobe is enabled
RW # isn't present, thus by default it is grounded
*/
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
    
Adafruit_DS3502 ds3502; //incase we don't use, feel free to delete.



void setup() {
    Serial.begin(115200); //cntrl + , to find IntelliSense engine defualt -> parser to turn off error message.
    Wire.begin();
    lcd.begin(16,2);
    ds3502.begin();                             //might not need adafruit stuff so can delete probably
    pinMode(POWER_BUTTON_PIN, INPUT_PULLUP);



    //mutex(s)
    mutex_for_data = xSemaphoreCreateMutex();
    mutex_for_i2c = xSemaphoreCreateMutex();

    
    
    //hardware enabler
    pinMode(SaveButtonDigital, INPUT_PULLUP);
    pinMode(PowerButtonDigital, INPUT_PULLUP);
    pinMode(JumpButtonDigital, INPUT_PULLUP);
    
    
    
    
    
    //Tasks
    xTaskCreate(PowerButtonTask, "PowerT", 256, NULL, PRIORITY_HIGH, NULL);             //may need to swap from 256 to larger or smaller number.
    xTaskCreate(VolumeControlTask, "VolumeT", 256, NULL, PRIORITY_MID, NULL);          //tasks priorty higher # = higher piority? (I thought it was the other way around)
    xTaskCreate(TunerControlTask, "TunerT", 256, NULL, PRIORITY_MID, NULL);
    xTaskCreate(InputSamplingTask, "InputT", 256, NULL, PRIORITY_MID, NULL);
    xTaskCreate(DisplayTask, "DisplayT", 256, NULL, PRIORITY_LOW, NULL);
    
    xTaskCreate(SaveStateTask, "SaveStateT", 256, NULL, PRIORITY_MID, NULL);           //I set priority to mid, as it's less of an interrupt than power

   

    //start teh awersome scheduler
    vTaskStartScheduler();
}

void loop() {
   
}
