// Practice 6a - Level 3: Protect a Shared Counter (Copy Before Print)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

volatile uint32_t sharedCount = 0;
SemaphoreHandle_t dataMutex = NULL;

void vWorkerTask(void *pvParameter)
{
    const char *label = (const char *)pvParameter;

    for (;;)
    {
        uint32_t localCopy = 0;
        bool got = false;

        if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE)
        {
            sharedCount = sharedCount + 1;
            localCopy = sharedCount; // Copy while locked
            xSemaphoreGive(dataMutex); // Unlock BEFORE slow Serial print!
            got = true;
        }

        if (got)
        {
            Serial.print(label);
            Serial.print(" -> ");
            Serial.println(localCopy);
        }
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void setup()
{
    Serial.begin(115200);
    dataMutex = xSemaphoreCreateMutex();

    if (dataMutex == NULL)
    {
        Serial.println("ERROR: Mutex creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vWorkerTask, "Worker0", 2048, (void *)"Core0", 1, NULL, 0);
    xTaskCreatePinnedToCore(vWorkerTask, "Worker1", 2048, (void *)"Core1", 1, NULL, 1);
}

void loop()
{
}
