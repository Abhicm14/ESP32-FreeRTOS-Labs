// Lab: Basic 2a - Context Switch (ESP32 + FreeRTOS)
// Concept: Kernel saves & restores each task's state (registers + stack)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Passed on ESP32-D0WD-V3 (Arduino-ESP32 3.3.12); both tasks reported Core 1.

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    int countA = 0; // Stored on Task A's private stack

    for (;;)
    {
        countA++;
        Serial.print("Task A: ");
        Serial.println(countA);
        vTaskDelay(pdMS_TO_TICKS(100)); // Switch point
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    int countB = 0; // Stored on Task B's private stack

    for (;;)
    {
        countB++;
        Serial.print("Task B: ");
        Serial.println(countB);
        vTaskDelay(pdMS_TO_TICKS(300)); // Switch point
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    // Pinned to Core 1 so both tasks share one CPU core and truly context-switch.
    xTaskCreatePinnedToCore(vTaskA, "TaskA", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vTaskB, "TaskB", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
