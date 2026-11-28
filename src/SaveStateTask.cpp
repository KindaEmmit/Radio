/*
 * SaveStateTask.cpp
 */

#include <Arduino_FreeRTOS.h>
#include "taskDefs.h"
volatile int previouslyPressed = 0; // 0 = no, 1 = saveState, 2 = jumpTo


void SaveStateTask(void *pvParameters) {
    /* TODO */

    //will depend on two buttons, one to save a station and one to jump to that station to listen
    //(might seperate into two tasks but idk)
    
    for(;;){
        //check if button 1 or button 2 pressed
        int SaveButton_state = digitalRead(SaveButtonDigital); //LOW = pressed
        int JumpButton_state = digitalRead(JumpButtonDigital);

        //button 1 should take priority here (saving take prioirty over jumping)
        if(SaveButton_state == LOW && previouslyPressed != 1){ //if pressed, overwrite save state
            if(xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE){
                favoriteStation = freqValue;
                previouslyPressed = 1;
                xSemaphoreGive(mutex_for_data);
            }    

        }else if(JumpButton_state == LOW && previouslyPressed != 2){  
            if(xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE){      
                goFavoriteStation = true;
                previouslyPressed = 2;
                xSemaphoreGive(mutex_for_data);
            }    
        }else{
            previouslyPressed = 0;
        }

        


        //if button 2 pressed, enter mutex, and somehow trigger tuner to jump to the frequency we need.
        
        
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}