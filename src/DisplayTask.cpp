/*
 * DisplayTask.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <LiquidCrystal.h> //https://docs.arduino.cc/libraries/liquidcrystal/


#include <lib/FreeRTOS-Kernel-v10.5.1/mpu_wrappers.h>
void DisplayTask(void *pvParameters) {
    /* TODO */
    /*gets global variables from volume and tuner control (just reads, doesn't update)*/
    /*
    - 1-10 volume scale VYY (V for volume YY represents 00-10)
    - FM XXX.X

    Display Look: FM XXX.X VYY
    */




    //mutex here
    //display data
    //mutex here


    

    vTaskDelay(pdMS_TO_TICKS(250));
    
}
