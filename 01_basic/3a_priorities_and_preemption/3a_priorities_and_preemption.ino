// Lab: Basic 3a - Priorities & Preemption (ESP32 + FreeRTOS)
// Concept: Higher priority number wins the CPU and preempts lower tasks
// Hardware: Standalone ESP32-DevKitC (onboard LED on GPIO 2, Serial: 115200 baud)
// Status: Passed on ESP32-D0WD-V3 (Arduino-ESP32 3.3.12); onboard LED blinked.

const int LED_PIN = 2;

void vLowTask(void *pvParameter)
{
    (void)pvParameter;
    pinMode(LED_PIN, OUTPUT);

    for (;;)
    {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN));
        Serial.println("LOW (priority 1) running");
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void vHighTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println(">>> HIGH (priority 2) takes CPU");

        // Short busy work so priority 1 cannot run until priority 2 finishes
        // (Arduino delay() calls vTaskDelay() internally, which would yield.)
        TickType_t start = xTaskGetTickCount();
        while (xTaskGetTickCount() - start < pdMS_TO_TICKS(500)) {}

        Serial.println("<<< HIGH (priority 2) done");
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void setup()
{
    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    // Pinned to Core 1 so both tasks share one CPU core and preemption is visible.
    xTaskCreatePinnedToCore(vLowTask, "Low", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vHighTask, "High", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
