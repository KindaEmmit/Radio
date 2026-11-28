/*
 * InputSamplingTask.cpp
 */
//#include "utils.h"
#include <Arduino_FreeRTOS.h>
#include <Wire.h>
#include <TEA5767Radio.h>
#include "taskDefs.h"



void InputSamplingTask(void *pvParameters) {
    volatile int oldFreq = -1;
    /* TODO */
    //SDA (i2c) data goes to pin A4
    //SCL (i2c) clock goes to pin A5
    
    /*
    • Pin 1 (Left Terminal): Ground (GND) or one end of the internal resistive track.
    • Pin 2 (Middle Terminal): Wiper (Output / Signal). This pin moves along the carbon film as you turn the shaft.
    • Pin 3 (Right Terminal): Reference Voltage (\(V_{CC}\) / Input) or the opposite end of the resistive track.    
    */
    
    for(;;){
    //do stuff with the TEA library
        if(xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE){ //might need to make this i2c mutex
            if(oldFreq != freqValue){
                radio.setFrequency(freqValue/10.0);
                oldFreq = freqValue;
            }
            xSemaphoreGive(mutex_for_data);
        }    

        

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
