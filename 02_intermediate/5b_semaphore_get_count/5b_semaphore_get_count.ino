// Lab: Intermediate 5b - Semaphore Count Inspection & Timed Take (ESP32 + FreeRTOS)
// Concept: Concept 5b — uxSemaphoreGetCount(), timed xSemaphoreTake()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t eventSem = NULL;

void vGiverTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        xSemaphoreGive(eventSem);
        Serial.print("After Give, count = ");
        Serial.println((unsigned long)uxSemaphoreGetCount(eventSem));
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vTakerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        // Timed wait: waits up to 700 ms instead of blocking forever.
        if (xSemaphoreTake(eventSem, pdMS_TO_TICKS(700)) == pdTRUE)
        {
            Serial.print("  Taken! count = ");
            Serial.println((unsigned long)uxSemaphoreGetCount(eventSem));
        }
        else
        {
            Serial.println("  Timeout (no event in 700 ms)");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    eventSem = xSemaphoreCreateBinary();

    if (eventSem == NULL)
    {
        Serial.println("ERROR: Semaphore creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vGiverTask, "Giver", 2048, NULL, 1, NULL);
    xTaskCreate(vTakerTask, "Taker", 2048, NULL, 1, NULL);
}

void loop()
{
}
