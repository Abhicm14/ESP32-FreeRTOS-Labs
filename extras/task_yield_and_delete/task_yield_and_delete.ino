// Lab: Intermediate - Cooperative Yield & Task Delete (ESP32 + FreeRTOS)
// Concept: Concept 3 (Part 0) — taskYIELD(), vTaskDelete()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTempTask(void *pvParameter)
{
    (void)pvParameter;

    for (int i = 1; i <= 5; i++)
    {
        Serial.print("Temp task run #");
        Serial.println(i);
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    Serial.println("Temp task deleting itself...");
    vTaskDelete(NULL); // NULL = delete self; frees stack via Idle task
}

void vYieldTask(void *pvParameter)
{
    const char *label = (const char *)pvParameter;

    for (;;)
    {
        Serial.print(label);
        Serial.println(" yielding CPU");
        taskYIELD(); // Offer CPU once to an equal-priority ready task
        vTaskDelay(pdMS_TO_TICKS(700));
    }
}

void setup()
{
    Serial.begin(115200);

    // Pinned to Core 1 so cooperative yield between equal-priority tasks is clear.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTempTask, "Temp", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vYieldTask, "YieldA", 2048, (void *)"YieldA", 1, NULL, 1);
    xTaskCreatePinnedToCore(vYieldTask, "YieldB", 2048, (void *)"YieldB", 1, NULL, 1);
}

void loop()
{
}
