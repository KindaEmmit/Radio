/*
 * main.cpp
 */
#include <Arduino_FreeRTOS.h>
#include <Wire.h>
#include "taskDefs.h"
#include <LiquidCrystal.h>

extern TEA5767Radio radio = TEA5767Radio();

const int PRIORITY_HIGH = 3;
const int PRIORITY_MID = 2;
const int PRIORITY_LOW = 1;

const int JUMP_BTN_PIN = 7;
const int SAVE_BTN_PIN = 8;

const int TUNER_KNOB_PIN = A0;

const int FM_LOW = 878;
const int FM_HIGH = 1080;

//TaskHandle_t displayHandle, tunerHandle, saveStateHandle, inputHandle; //<-- only used if we go through with power  button stuff


//semaphore creation in main
SemaphoreHandle_t mutex_for_data;


LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
    

struct SharedMemory {
    volatile float frequency;
    volatile float previous_frequency;
    volatile float saved_frequency;
    volatile bool on_saved_frequency;
    volatile float knob_pos_at_jump; // Store the knob position at the time of the jump
};

SharedMemory data = {0, 0, 0, false, 0};

void TunerControlTask(void *pvParameters) { // This task reads the values from the tuner knob and updates the SharedMemory structure accordingly.
    while (true) {
        int freqValueAnalog = analogRead(TUNER_KNOB_PIN);
        int freqValueDigital = map(freqValueAnalog, 0, 1023, FM_LOW, FM_HIGH); // Map to 87.8 MHz to 108.0 MHz range
        float tempFrequency = freqValueDigital / 10.0f; // Convert to MHz

        if (xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE) {
            if (data.on_saved_frequency) {
                if (abs(freqValueAnalog - data.knob_pos_at_jump) >= 10) { // If the knob has been adjusted while on the saved frequency, exit saved frequency mode
                    data.on_saved_frequency = false;
                    data.frequency = tempFrequency; // Update the current frequency in shared memory
                } 
            } else {
                data.frequency = tempFrequency; // Update the current frequenScy in shared memory
            }
            
            data.previous_frequency = data.frequency;

            xSemaphoreGive(mutex_for_data);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    
}

void DisplayTask(void *pvParameters) { // This task displays the currect and saved frequencies on the LCD according to values in memory.
    while (true) {
        if (xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE) {
            lcd.clear();
            lcd.print("FM Freq: " + String(data.frequency)); // Print current frequency on top line
            lcd.setCursor(0, 1);
            if (data.saved_frequency > 0) {
                lcd.print("Saved Freq: " + String(data.saved_frequency)); // Print saved frequency on bottom line
            } else {
                lcd.print("Saved Freq: N/A"); // If a frequency hasn't been saved yet, display this on bottom line instead
            }

            xSemaphoreGive(mutex_for_data);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
}

void RadioFrequencyTask(void *pvParameters) { // This task updates the radio's frequency based on the current frequency in shared memory.
    float targetFrequency;
        float lastFrequency = 0.0f;

    while (true) {

        if (xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE) {
            if (data.on_saved_frequency) {
                targetFrequency = data.saved_frequency;
            } else {
                targetFrequency = data.frequency;
            }
            xSemaphoreGive(mutex_for_data);

            if (targetFrequency != lastFrequency) {
                radio.setFrequency(targetFrequency);
                lastFrequency = targetFrequency;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void SaveStateTask(void *pvParameters) { // This task manages the functionality of the save and jump buttons.
    while (true) {
        if (digitalRead(SAVE_BTN_PIN) == LOW) { // If the save button is pressed
            vTaskDelay(pdMS_TO_TICKS(50)); // Debounce delay
            if (digitalRead(SAVE_BTN_PIN) == LOW) { // Check again to confirm
                if (xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE) {
                    data.saved_frequency = data.frequency; // Save the current frequency
                    xSemaphoreGive(mutex_for_data);
                }
            }
        }

        if (digitalRead(JUMP_BTN_PIN) == LOW) { // If the jump button is pressed
            vTaskDelay(pdMS_TO_TICKS(50)); // Debounce delay
            if (digitalRead(JUMP_BTN_PIN) == LOW) { // Check again to confirm
                if (xSemaphoreTake(mutex_for_data, portMAX_DELAY) == pdTRUE) {
                    data.knob_pos_at_jump = analogRead(TUNER_KNOB_PIN); // Store the knob position at the time of the jump
                    data.frequency = data.saved_frequency; // Jump to the saved frequency
                    data.on_saved_frequency = true; // Jump to the saved frequency
                    xSemaphoreGive(mutex_for_data);
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    lcd.begin(16,2);


    //mutex(s)
    mutex_for_data = xSemaphoreCreateMutex();

    
    
    //hardware enabler
    pinMode(SAVE_BTN_PIN, INPUT_PULLUP);
    //pinMode(PowerButtonDigital, INPUT_PULLUP);
    pinMode(JUMP_BTN_PIN, INPUT_PULLUP);
    
    
    
    
    
    //Tasks
    xTaskCreate(TunerControlTask, "TunerT", 256, NULL, PRIORITY_HIGH, NULL);
    xTaskCreate(DisplayTask, "DisplayT", 256, NULL, PRIORITY_LOW, NULL);
    xTaskCreate(RadioFrequencyTask, "RadioFreqT", 256, NULL, PRIORITY_HIGH, NULL);
    xTaskCreate(SaveStateTask, "SaveStateT", 256, NULL, PRIORITY_MID, NULL);

   

    //start teh awersome scheduler
    vTaskStartScheduler();
}

void loop() {
   
}

