// Practice 3a - Level 4: Starvation Experiment on Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)
// WARNING: Keep pinned to Core 1 (avoid starving Core 0 Wi-Fi/system tasks).

const bool HIGH_BLOCKS = false; // Change to true to let LOW run again!

void vLowTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.println("LOW alive (prio 1)");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vHighTask(void *pvParameter)
{
    (void)pvParameter;
    uint32_t loops = 0;

    for (;;)
    {
        loops++;
        if (loops % 200000 == 0)
        {
            Serial.println("HIGH hogging Core 1 (prio 3)");
        }
        if (HIGH_BLOCKS)
        {
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vLowTask, "Low", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vHighTask, "High", 2048, NULL, 3, NULL, 1);
}

void loop()
{
}
