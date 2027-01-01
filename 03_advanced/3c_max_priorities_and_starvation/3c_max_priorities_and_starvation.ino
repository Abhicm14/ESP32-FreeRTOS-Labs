// Lab: Advanced 3c - Max Priorities & Starvation Behavior (ESP32 + FreeRTOS)
// Concept: Concept 3c — configMAX_PRIORITIES, CPU starvation demo (Core 1, prio 3 vs 1)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

// Keep pinned to Core 1; avoid hogging Core 0 or priority configMAX_PRIORITIES - 1 (24)
// so Wi-Fi/system tasks and the watchdog are not starved.
const bool URGENT_BLOCKS = true; // Set false to observe HEART starvation on Core 1

void vUrgentTask(void *pvParameter)
{
    (void)pvParameter;
    uint32_t spins = 0;

    for (;;)
    {
        if (URGENT_BLOCKS)
        {
            Serial.println("urgent check");
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
        else
        {
            spins++;
            if (spins % 200000 == 0)
            {
                Serial.println("URGENT hogging Core 1 (no delay!)");
            }
        }
    }
}

void vHeartbeatTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println("alive");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void setup()
{
    Serial.begin(115200);
    Serial.print("configMAX_PRIORITIES = ");
    Serial.println(configMAX_PRIORITIES); // 25 on ESP32 Arduino (priorities 0..24)

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vUrgentTask, "URGENT", 2048, NULL, 3, NULL, 1);
    xTaskCreatePinnedToCore(vHeartbeatTask, "HEART", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
