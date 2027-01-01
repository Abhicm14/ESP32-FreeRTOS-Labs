// Practice 06_mutexes - 6c: Recursive & Static Mutex
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

static StaticSemaphore_t staticBuf;
SemaphoreHandle_t staticM = NULL;
SemaphoreHandle_t recM = NULL;

void stepTwo()
{
    if (xSemaphoreTakeRecursive(recM, portMAX_DELAY) == pdTRUE)
    {
        Serial.println("  stepTwo locked recursive mutex (depth 2)");
        xSemaphoreGiveRecursive(recM);
    }
}

void vDemo(void *pvParameter)
{
    (void)pvParameter;
    if (xSemaphoreTakeRecursive(recM, portMAX_DELAY) == pdTRUE)
    {
        Serial.println("stepOne locked recursive mutex (depth 1)");
        stepTwo();
        xSemaphoreGiveRecursive(recM);
    }
    if (xSemaphoreTake(staticM, portMAX_DELAY) == pdTRUE)
    {
        Serial.println("staticM ok (0 heap bytes)");
        xSemaphoreGive(staticM);
    }
    for (;;) vTaskDelay(pdMS_TO_TICKS(5000));
}

void setup()
{
    Serial.begin(115200);
    recM = xSemaphoreCreateRecursiveMutex();
    staticM = xSemaphoreCreateMutexStatic(&staticBuf);
    if (recM == NULL || staticM == NULL) return;
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vDemo, "Demo", 2048, NULL, 1, NULL);
}

void loop()
{
}
