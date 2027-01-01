// Practice 05_semaphores - 5c: Counting Semaphore Burst Events
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t burstSem = NULL;

void vBurstGiver(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        for (int i = 1; i <= 3; i++)
        {
            xSemaphoreGive(burstSem);
            Serial.print("Burst give #");
            Serial.print(i);
            Serial.print(" | count = ");
            Serial.println((unsigned long)uxSemaphoreGetCount(burstSem));
        }
        vTaskDelay(pdMS_TO_TICKS(4000));
    }
}

void vSlowTaker(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(burstSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("  Handled 1 | remaining = ");
            Serial.println((unsigned long)uxSemaphoreGetCount(burstSem));
            vTaskDelay(pdMS_TO_TICKS(700));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    burstSem = xSemaphoreCreateCounting(5, 0);
    if (burstSem == NULL) return;
    // Pinned to Core 1, Giver (prio 2) > Taker (prio 1) so all 3 gives queue up first.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vSlowTaker, "Taker", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vBurstGiver, "Giver", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
