// Practice 05_semaphores - 5b: Timed Take & Count Inspection
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t evSem = NULL;

void vGiver(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        xSemaphoreGive(evSem);
        Serial.print("Gave! count = ");
        Serial.println((unsigned long)uxSemaphoreGetCount(evSem));
        vTaskDelay(pdMS_TO_TICKS(1800));
    }
}

void vTaker(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(evSem, pdMS_TO_TICKS(600)) == pdTRUE)
        {
            Serial.print("  Taken! count = ");
            Serial.println((unsigned long)uxSemaphoreGetCount(evSem));
        }
        else
        {
            Serial.println("  Timeout (600 ms elapsed)");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    evSem = xSemaphoreCreateBinary();
    if (evSem == NULL) return;
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vGiver, "Giver", 2048, NULL, 1, NULL);
    xTaskCreate(vTaker, "Taker", 2048, NULL, 1, NULL);
}

void loop()
{
}
