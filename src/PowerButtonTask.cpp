/*
 * PowerButtonTask.cpp
 */

#include <Arduino_FreeRTOS.h>
#include "taskDefs.h"


void PowerButtonTask(void *pvParameters) {
    /* TODO */

    //set previously pressed to false

    for(;;){
        //LOOP
        //get current button status
        //check if pressed and NOT previously pressed
        radioOnOff = !radioOnOff;
        if(radioOnOff){//on
        //lcd on, mutex enter, resume tasks, volume old volume

        } else {//off
            //lcd off, mutex enter, suspend tasks, volume zero

        }
        //prevPressed = pressed
        //end loop
        
        

        vTaskDelay(pdMS_TO_TICKS(50));

    }

}
