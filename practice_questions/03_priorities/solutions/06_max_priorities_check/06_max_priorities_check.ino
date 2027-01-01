// Practice 03_priorities - 3c: configMAX_PRIORITIES & Safe Ceiling
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vStatusTask(void *pvParameter)
{
    const char *label = (const char *)pvParameter;
    for (;;)
    {
        Serial.print(label);
        Serial.print(" prio = ");
        Serial.println((int)uxTaskPriorityGet(NULL));
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);
    Serial.print("configMAX_PRIORITIES = ");
    Serial.println(configMAX_PRIORITIES); // 25 on ESP32 Arduino (0..24)

    // Safe small numbers on Core 1; avoid hogging priority 24 or Core 0.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vStatusTask, "Low", 2048, (void *)"Low", 0, NULL, 1);
    xTaskCreatePinnedToCore(vStatusTask, "High", 2048, (void *)"High", 3, NULL, 1);
}

void loop()
{
}
