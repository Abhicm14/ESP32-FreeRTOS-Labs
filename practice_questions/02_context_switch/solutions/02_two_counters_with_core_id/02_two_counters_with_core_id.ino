// Practice 2a - Level 2: Prove Both Tasks Share Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    int countA = 0;

    for (;;)
    {
        countA++;
        Serial.print("Task A [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(countA);
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    int countB = 0;

    for (;;)
    {
        countB++;
        Serial.print("Task B [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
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
