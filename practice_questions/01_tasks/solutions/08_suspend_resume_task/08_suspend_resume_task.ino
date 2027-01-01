// Practice 01_tasks - Task Control: Suspend & Resume
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

TaskHandle_t blinkLogHandle = NULL;

void vLogTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.println("Active...");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vControlTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));
        vTaskSuspend(blinkLogHandle);
        Serial.println(">> Suspended");
        vTaskDelay(pdMS_TO_TICKS(2000));
        vTaskResume(blinkLogHandle);
        Serial.println(">> Resumed");
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vLogTask, "Log", 2048, NULL, 1, &blinkLogHandle, 1);
    xTaskCreatePinnedToCore(vControlTask, "Ctrl", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
