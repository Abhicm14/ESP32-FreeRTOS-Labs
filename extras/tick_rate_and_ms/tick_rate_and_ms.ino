// Lab: Intermediate - Tick Rate & Millisecond Conversion (ESP32 + FreeRTOS)
// Concept: Concepts 2 & 4 (Part 0) — pdTICKS_TO_MS(), configTICK_RATE_HZ, xTaskGetTickCount()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTickInfoTask(void *pvParameter)
{
    (void)pvParameter;

    Serial.print("configTICK_RATE_HZ = ");
    Serial.println(configTICK_RATE_HZ);

    for (;;)
    {
        TickType_t ticks = xTaskGetTickCount();
        uint32_t ms = pdTICKS_TO_MS(ticks);

        Serial.print("ticks = ");
        Serial.print((unsigned long)ticks);
        Serial.print("  |  uptime ms = ");
        Serial.println((unsigned long)ms);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vTickInfoTask, "TickInfo", 2048, NULL, 1, NULL);
}

void loop()
{
}
