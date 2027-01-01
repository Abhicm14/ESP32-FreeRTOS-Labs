// Practice 6a - Level 1: Mixed-Up Serial Lines (No Mutex)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.print("Task A: ");
        Serial.print("[1] ");
        Serial.print("[2] ");
        Serial.println("[3]");
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        Serial.print("Task B: ");
        Serial.print("<1> ");
        Serial.print("<2> ");
        Serial.println("<3>");
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void setup()
{
    Serial.begin(115200);
    // Pinned to different cores to make overlapping Serial output visible.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTaskA, "TaskA", 2048, NULL, 1, NULL, 0);
    xTaskCreatePinnedToCore(vTaskB, "TaskB", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
