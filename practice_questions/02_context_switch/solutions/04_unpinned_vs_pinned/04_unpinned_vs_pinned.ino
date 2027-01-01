// Practice 2a - Level 4: Unpinned vs Pinned (Three Tasks)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Task A (pinned C1) [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Task B (pinned C1) [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vTaskC(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Task C (unpinned)  [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTaskA, "TaskA", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vTaskB, "TaskB", 2048, NULL, 1, NULL, 1);
    xTaskCreate(vTaskC, "TaskC", 2048, NULL, 1, NULL); // Scheduler chooses core
}

void loop()
{
}
