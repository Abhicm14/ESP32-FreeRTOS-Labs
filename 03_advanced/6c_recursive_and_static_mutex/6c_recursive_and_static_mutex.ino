// Lab: Advanced 6c - Recursive & Static Mutex (ESP32 + FreeRTOS)
// Concept: Concept 6c — xSemaphoreCreateRecursiveMutex(), xSemaphoreTakeRecursive(),
//          xSemaphoreGiveRecursive(), xSemaphoreCreateMutexStatic(), vSemaphoreDelete()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

static StaticSemaphore_t staticMutexBuf;
SemaphoreHandle_t staticMutex = NULL;
SemaphoreHandle_t recMutex = NULL;

float tempC = 25.0f;
float humPct = 50.0f;

void innerHelper()
{
    if (xSemaphoreTakeRecursive(recMutex, portMAX_DELAY) == pdTRUE)
    {
        humPct = tempC * 2.0f;
        Serial.print("  inner locked (depth 2) hum=");
        Serial.println(humPct, 1);
        xSemaphoreGiveRecursive(recMutex); // Give #1 (depth 2 -> 1)
    }
}

void vDemoTask(void *pvParameter)
{
    (void)pvParameter;

    // 1. Recursive mutex: same task locks twice without self-deadlock.
    if (xSemaphoreTakeRecursive(recMutex, portMAX_DELAY) == pdTRUE)
    {
        tempC = 27.5f;
        Serial.print("outer locked (depth 1) temp=");
        Serial.println(tempC, 1);
        innerHelper();
        xSemaphoreGiveRecursive(recMutex); // Give #2 (depth 1 -> 0, unlocked)
    }

    // 2. Static mutex: allocated with zero heap usage.
    if (xSemaphoreTake(staticMutex, portMAX_DELAY) == pdTRUE)
    {
        Serial.println("staticMutex locked and unlocked (0 heap bytes).");
        xSemaphoreGive(staticMutex);
    }

    // 3. Delete heap-created recursive mutex once no task references it.
    vSemaphoreDelete(recMutex);
    recMutex = NULL;
    Serial.println("recMutex deleted; demo complete (idling).");

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void setup()
{
    Serial.begin(115200);

    recMutex = xSemaphoreCreateRecursiveMutex();
    staticMutex = xSemaphoreCreateMutexStatic(&staticMutexBuf);

    if (recMutex == NULL || staticMutex == NULL)
    {
        Serial.println("ERROR: Mutex creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vDemoTask, "MutexDemo", 2048, NULL, 1, NULL);
}

void loop()
{
}
