// Practice 01_tasks - 1c: Stack High-Water Mark & Task State
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

TaskHandle_t workerHandle = NULL;

void vWorker(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.print("Worker free stack (bytes) = ");
        Serial.println((unsigned long)uxTaskGetStackHighWaterMark(NULL));
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void vInspector(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        eTaskState st = eTaskGetState(workerHandle);
        Serial.print("Worker state code = ");
        Serial.println((int)st); // 0=Running,1=Ready,2=Blocked,3=Suspended,4=Deleted
        vTaskDelay(pdMS_TO_TICKS(750));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vWorker, "Worker", 2048, NULL, 1, &workerHandle, 0);
    xTaskCreatePinnedToCore(vInspector, "Inspect", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
