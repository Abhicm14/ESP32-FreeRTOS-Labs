// Lab: Intermediate 3b - Task Priority Get & Set (ESP32 + FreeRTOS)
// Concept: Concept 3b — uxTaskPriorityGet(), vTaskPrioritySet(), xTaskGetCurrentTaskHandle()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

TaskHandle_t workerHandle = NULL;

void vWorkerTask(void *pvParameter)
{
    (void)pvParameter;

    TaskHandle_t self = xTaskGetCurrentTaskHandle();

    for (;;)
    {
        Serial.print("Priority = ");
        Serial.println((int)uxTaskPriorityGet(self));
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vControllerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        UBaseType_t now = uxTaskPriorityGet(workerHandle);

        if (now < 2)
        {
            vTaskPrioritySet(workerHandle, 2);
            Serial.print("Priority Raised to = ");
            Serial.println((int)uxTaskPriorityGet(workerHandle));
        }
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void setup()
{
    Serial.begin(115200);

    // Pinned to Core 1 so priority changes take effect on one CPU core.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vWorkerTask, "Worker", 2048, NULL, 1, &workerHandle, 1);
    xTaskCreatePinnedToCore(vControllerTask, "Controller", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
