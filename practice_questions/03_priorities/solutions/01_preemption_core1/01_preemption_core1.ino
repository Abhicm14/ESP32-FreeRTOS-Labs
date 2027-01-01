// Practice 3a - Level 1: Preemption on Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vLowTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println("LOW (prio 1) running");
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void vHighTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println(">>> HIGH (prio 2) start");
        TickType_t start = xTaskGetTickCount();
        while (xTaskGetTickCount() - start < pdMS_TO_TICKS(400)) {}
        Serial.println("<<< HIGH (prio 2) done");
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vLowTask, "Low", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vHighTask, "High", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
