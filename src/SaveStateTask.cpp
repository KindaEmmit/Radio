/*
 * SaveStateTask.cpp
 */

#include <Arduino_FreeRTOS.h>



void SaveStateTask(void *pvParameters) {
    /* TODO */

    //will depend on two buttons, one to save a station and one to jump to that station to listen
    //(might seperate into two tasks but idk)
    

    //check if button 1 or button 2 pressed
    //button 1 should take priority here (saving take prioirty over jumping)


    //if pressed, overwrite save state


    //if button 2 pressed, enter mutex, and somehow trigger tuner to jump to the frequency we need.
    

    vTaskDelay(pdMS_TO_TICKS(50));
    
}