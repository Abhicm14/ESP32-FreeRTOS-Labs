// Practice 3a - Level 2: Swap the Priorities
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vFastTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println("FAST (prio 2) preempted heavy work!");
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void vHeavyTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println(">>> HEAVY (prio 1) start");
        TickType_t start = xTaskGetTickCount();
        while (xTaskGetTickCount() - start < pdMS_TO_TICKS(400)) {}
        Serial.println("<<< HEAVY (prio 1) done");
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vHeavyTask, "Heavy", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vFastTask, "Fast", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
