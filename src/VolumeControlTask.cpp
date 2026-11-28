#include <Arduino_FreeRTOS.h>
#include "taskDefs.h"


void VolumeControlTask(void *pvParameters) {
    /* TODO */

    /*
    • Pin 1 (Left Terminal): Ground (GND) or one end of the internal resistive track.
    • Pin 2 (Middle Terminal): Wiper (Output / Signal). This pin moves along the carbon film as you turn the shaft.
    • Pin 3 (Right Terminal): Reference Voltage (\(V_{CC}\) / Input) or the opposite end of the resistive track.    
    */


    //mutex here
    //write data
    //mutex here
    

    vTaskDelay(pdMS_TO_TICKS(100));
    
}
