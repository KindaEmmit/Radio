/*
 * DisplayTask.cpp
 */
#include "taskDefs.h"
#include <Arduino_FreeRTOS.h>
#include <LiquidCrystal.h> //https://docs.arduino.cc/libraries/liquidcrystal/
//#include <string.h>

volatile int prevFreq = 899; //placeHolder From Cousin
volatile int prevFav = 899;

void DisplayTask(void *pvParameters) {
    /* TODO */
    /*gets global variables from volume and tuner control (just reads, doesn't update)*/
    /*
    - 1-10 volume scale VYY (V for volume YY represents 00-10)
    - FM XXX.X

    Display Look: FM XXX.X VYY
    */
    int currentFrequency = 0;
    int currentFavorite = 0;
    for(;;){
            //mutex here
            //get data from global variables
        if(xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE){
            currentFrequency = freqValue;
            currentFavorite = favoriteStation;
            xSemaphoreGive(mutex_for_data);
        }    

        if(prevFreq != currentFrequency || prevFav != currentFavorite){
            prevFreq = currentFrequency;
            prevFav = currentFavorite;
            lcd.clear();
            


            //string total 
            //strcat

            String cumulative_string = "FM " + String(currentFrequency/10) + "." + String(currentFrequency%10) + "\nFav FM " + String(currentFavorite/10) + "." + String(currentFavorite%10);
            lcd.print(cumulative_string); //print //might need string library 
            
        }



        //mutex here
        //display data
        //mutex here


        

        vTaskDelay(pdMS_TO_TICKS(250));
    }
}
