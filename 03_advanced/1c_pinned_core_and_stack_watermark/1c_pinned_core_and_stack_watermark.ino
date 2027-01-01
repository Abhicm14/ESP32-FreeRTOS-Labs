// Lab: Advanced 1c - Pinned Core & Stack High Water Mark (ESP32 + FreeRTOS)
// Concept: Concept 1c — xTaskCreatePinnedToCore(), uxTaskGetStackHighWaterMark(), xPortGetCoreID()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vPinnedTask(void *pvParameter)
{
    const char *label = (const char *)pvParameter;

    for (;;)
    {
        // On ESP32 Arduino (StackType_t = uint8_t), this returns BYTES remaining.
        UBaseType_t minFreeBytes = uxTaskGetStackHighWaterMark(NULL);

        Serial.print(label);
        Serial.print(" | Core ");
        Serial.print(xPortGetCoreID());
        Serial.print(" | min free stack = ");
        Serial.print((unsigned long)minFreeBytes);
        Serial.println(" bytes");

        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void setup()
{
    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vPinnedTask, "Core0Task", 2048, (void *)"Core0Task", 1, NULL, 0);
    xTaskCreatePinnedToCore(vPinnedTask, "Core1Task", 3072, (void *)"Core1Task", 1, NULL, 1);
}

void loop()
{
}
