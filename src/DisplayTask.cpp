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


    //help
    //DFR0063 shield wiring (4-bit mode): RS=8, E=9, D4 D5 D6 D7 = 4,5,6,7
    /*
    D0-3 can be ommitted, says Screen in 4bit mode
    RS # where # is the pin connected to arduino RS
    E # where # is the pin that dictates if strobe is enabled
    RW # isn't present, thus by default it is grounded
    */
    LiquidCrystal lcd(8, 9, 4, 5, 6, 7);


    

    

    vTaskDelay(pdMS_TO_TICKS(250));
    
}
