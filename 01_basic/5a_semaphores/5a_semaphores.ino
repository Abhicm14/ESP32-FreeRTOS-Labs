// Lab: Basic 05 - Binary Semaphores (ESP32 + FreeRTOS)
// Concept: xSemaphoreCreateBinary(), xSemaphoreGive(), xSemaphoreTake()

SemaphoreHandle_t syncSem = NULL;

void vGiverTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        xSemaphoreGive(syncSem);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vTakerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(syncSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Event signaled");
        }
    }
}

void setup()
{
    Serial.begin(115200);

    syncSem = xSemaphoreCreateBinary();

    if (syncSem == NULL)
    {
        Serial.println("Semaphore is not created Successfully");
    }
    else
    {
        Serial.println("Semaphore Created Successfully");

        // ESP32 FreeRTOS stack sizes are in BYTES (not words).
        xTaskCreate(vTakerTask, "Taker", 2048, NULL, 1, NULL);
        xTaskCreate(vGiverTask, "Giver", 2048, NULL, 1, NULL);
    }
}

void loop()
{
}
