/*
 * InputSamplingTask.cpp
 */
//#include "utils.h"
#include <Arduino_FreeRTOS.h>



void InputSamplingTask(void *pvParameters) {
    /* TODO */
    //SDA (i2c) data goes to pin A4
    //SCL (i2c) clock goes to pin A5
    
    /*
    • Pin 1 (Left Terminal): Ground (GND) or one end of the internal resistive track.
    • Pin 2 (Middle Terminal): Wiper (Output / Signal). This pin moves along the carbon film as you turn the shaft.
    • Pin 3 (Right Terminal): Reference Voltage (\(V_{CC}\) / Input) or the opposite end of the resistive track.    
    */
    

    //do stuff with the TEA library
    

    vTaskDelay(pdMS_TO_TICKS(50));
    
}
