// Lab: Basic 06 - Mutexes (ESP32 + FreeRTOS)
// Concept: xSemaphoreCreateMutex(), protecting shared resources across tasks

SemaphoreHandle_t resourceMutex = NULL;
int sharedCounter = 0;

void vWorkerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(resourceMutex, pdMS_TO_TICKS(2000)) == pdTRUE)
        {
            sharedCounter++;
            Serial.println(sharedCounter);
            xSemaphoreGive(resourceMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    Serial.begin(115200);
    resourceMutex = xSemaphoreCreateMutex();

    if (resourceMutex == NULL)
    {
        Serial.println("Mutex is not Created Successfully");
    }
    else
    {
        Serial.println("Mutex is Created Successfully");
        // ESP32 FreeRTOS stack sizes are in BYTES (not words).
        xTaskCreate(vWorkerTask, "Worker 1", 2048, NULL, 1, NULL);
        xTaskCreate(vWorkerTask, "Worker 2", 2048, NULL, 1, NULL);
    }
}

void loop()
{
}
