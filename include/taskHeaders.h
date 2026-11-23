#ifndef taskHeaders
#define taskHeaders



void DisplayTask (void *pvParameters);
void InputSamplingTask (void *pvParameters);
void TunerControlTask (void *pvParameters);
void VolumeControlTask (void *pvParameters);
void PowerButtonTask (void *pvParameters);
void SaveStateTask (void *pvParameters);

#endif