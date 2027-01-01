// Practice 3a - Level 3: Three Priority Tiers on Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vLowTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.println("3. LOW    (prio 1)");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vNormalTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.println("2. NORMAL (prio 2)");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vUrgentTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.println("1. URGENT (prio 3)");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);
    // Created Low -> Normal -> Urgent to prove priority (not order) wins.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vLowTask, "Low", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vNormalTask, "Normal", 2048, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(vUrgentTask, "Urgent", 2048, NULL, 3, NULL, 1);
}

void loop()
{
}
