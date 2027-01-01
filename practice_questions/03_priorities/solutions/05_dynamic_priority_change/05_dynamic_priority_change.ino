// Practice 03_priorities - 3b: Dynamic Priority Get & Set
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

TaskHandle_t workerHandle = NULL;

void vWorker(void *pvParameter)
{
    (void)pvParameter;
    TaskHandle_t self = xTaskGetCurrentTaskHandle();
    for (;;)
    {
        Serial.print("Worker prio = ");
        Serial.println((int)uxTaskPriorityGet(self));
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vTuner(void *pvParameter)
{
    (void)pvParameter;
    bool boosted = false;
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));
        boosted = !boosted;
        UBaseType_t target = boosted ? 3 : 1;
        vTaskPrioritySet(workerHandle, target);
        Serial.print("Tuner set Worker prio -> ");
        Serial.println((int)target);
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vWorker, "Worker", 2048, NULL, 1, &workerHandle, 1);
    xTaskCreatePinnedToCore(vTuner, "Tuner", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
