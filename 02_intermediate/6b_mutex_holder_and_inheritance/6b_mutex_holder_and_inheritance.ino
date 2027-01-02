// Lab: Intermediate 6b - Mutex Holder & Priority Inheritance (ESP32 + FreeRTOS)
// Concept: Concept 6b — xSemaphoreGetMutexHolder(), priority inheritance
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t lockMutex = NULL;
SemaphoreHandle_t startHighSem = NULL;
TaskHandle_t lowHandle = NULL;

void vLowTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(lockMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Low took mutex; prio before High waits = ");
            Serial.println((int)uxTaskPriorityGet(NULL));

            // Check who holds the mutex right now.
            TaskHandle_t holder = xSemaphoreGetMutexHolder(lockMutex);
            Serial.print("Holder matches Low? ");
            Serial.println(holder == lowHandle ? "YES" : "NO");

            // Wake High (prio 3 on Core 1). High preempts immediately inside
            // xSemaphoreGive(), tries to take lockMutex, blocks on it, and
            // boosts Low to prio 3 before returning here on every cycle.
            xSemaphoreGive(startHighSem);

            Serial.print("Low prio while High waits (boosted!) = ");
            Serial.println((int)uxTaskPriorityGet(NULL));

            xSemaphoreGive(lockMutex);
            Serial.print("Low prio after Give (restored)       = ");
            Serial.println((int)uxTaskPriorityGet(NULL));
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vHighTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(startHighSem, portMAX_DELAY) == pdTRUE)
        {
            if (xSemaphoreTake(lockMutex, portMAX_DELAY) == pdTRUE)
            {
                Serial.println(">>> High acquired mutex!");
                xSemaphoreGive(lockMutex);
            }
        }
    }
}

void setup()
{
    Serial.begin(115200);
    lockMutex = xSemaphoreCreateMutex();
    startHighSem = xSemaphoreCreateBinary();

    if (lockMutex == NULL || startHighSem == NULL)
    {
        Serial.println("ERROR: Mutex or semaphore creation failed");
        return;
    }

    // Both pinned to Core 1 so High preempts immediately on Give and blocks
    // on lockMutex while Low holds it on every cycle.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vHighTask, "High", 2048, NULL, 3, NULL, 1);
    xTaskCreatePinnedToCore(vLowTask, "Low", 2048, NULL, 1, &lowHandle, 1);
}

void loop()
{
}
