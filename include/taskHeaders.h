#ifndef taskHeaders
#define taskHeaders



void DisplayTask (void *pvParameters);
void InputSamplingTask (void *pvParameters);
void TunerControlTask (void *pvParameters);
//void PowerButtonTask (void *pvParameters); REMOVED BECAUSE POWER BUTTON REMOVED
void SaveStateTask (void *pvParameters);

#endif