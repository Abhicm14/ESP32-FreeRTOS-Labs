// Practice 06_mutexes - 6b: Mutex Holder & Priority Inheritance
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t lockM = NULL;
SemaphoreHandle_t startHighSem = NULL;
TaskHandle_t lowH = NULL;

void vLow(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(lockM, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Low prio initial = ");
            Serial.print((int)uxTaskPriorityGet(NULL));
            Serial.print(" | holder==Low: ");
            Serial.println(xSemaphoreGetMutexHolder(lockM) == lowH ? "YES" : "NO");

            // Wake High (prio 3 on Core 1). High preempts immediately, blocks
            // on lockM while Low holds it, and boosts Low to prio 3 every cycle.
            xSemaphoreGive(startHighSem);

            Serial.print("Low prio boosted = ");
            Serial.println((int)uxTaskPriorityGet(NULL));
            xSemaphoreGive(lockM);
            Serial.print("Low prio restored = ");
            Serial.println((int)uxTaskPriorityGet(NULL));
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vHigh(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(startHighSem, portMAX_DELAY) == pdTRUE)
        {
            if (xSemaphoreTake(lockM, portMAX_DELAY) == pdTRUE)
            {
                Serial.println("  High got mutex!");
                xSemaphoreGive(lockM);
            }
        }
    }
}

void setup()
{
    Serial.begin(115200);
    lockM = xSemaphoreCreateMutex();
    startHighSem = xSemaphoreCreateBinary();
    if (lockM == NULL || startHighSem == NULL) return;
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vHigh, "High", 2048, NULL, 3, NULL, 1);
    xTaskCreatePinnedToCore(vLow, "Low", 2048, NULL, 1, &lowH, 1);
}

void loop()
{
}
