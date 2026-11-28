#include <Arduino_FreeRTOS.h>
#include "taskDefs.h"

volatile int previous_station = 899;

void TunerControlTask(void *pvParameters) {
    /* TODO */
    //MAKE GLOBAL VALUE IN A SEMAPHORE/MUTEX FOR RTOS IMPLEMENTATION
    /*
    • Pin 1 (Left Terminal): Ground (GND) or one end of the internal resistive track.
    • Pin 2 (Middle Terminal): Wiper (Output / Signal). This pin moves along the carbon film as you turn the shaft.
    • Pin 3 (Right Terminal): Reference Voltage (\(V_{CC}\) / Input) or the opposite end of the resistive track.    
    */

    for(;;){
        int analogValue = analogRead(TUNER_KNOB_PIN);
        long digitalValue = map(analogValue, 0, 1023, FM_LOW, FM_HIGH);
        Serial.println(analogValue);
        Serial.println(digitalValue);

        //might be able to streamline this by only entering mutex after 'if(goFavoriteStation)' and 'else if(digitalValue >= ...)'


        //mutex here
        if(xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE){
            if(goFavoriteStation){                  //write value 
                freqValue = favoriteStation;
                previous_station = freqValue;
                goFavoriteStation = false;
            }else if(freqValue >= (previous_station) || freqValue <= (previous_station)){ //the +/- 3 is to help ignore noise 
                freqValue++;
                previous_station = freqValue;
            }
            //end mutex
            xSemaphoreGive(mutex_for_data);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
}
