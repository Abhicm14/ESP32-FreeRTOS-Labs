// Practice 2a - Level 1: Two Private Counters on Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    int countA = 0; // Private to Task A's stack

    for (;;)
    {
        countA++;
        Serial.print("Task A: ");
        Serial.println(countA);
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    int countB = 0; // Private to Task B's stack

    for (;;)
    {
        countB++;
        Serial.print("Task B: ");
        Serial.println(countB);
        vTaskDelay(pdMS_TO_TICKS(700));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTaskA, "TaskA", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vTaskB, "TaskB", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
