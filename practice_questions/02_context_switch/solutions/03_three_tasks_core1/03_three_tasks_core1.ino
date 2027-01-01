// Practice 2a - Level 3: Three Tasks with Private Counters on Core 1
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vFastTask(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Fast   [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void vMediumTask(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Medium [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vSlowTask(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        count++;
        Serial.print("Slow   [Core ");
        Serial.print(xPortGetCoreID());
        Serial.print("]: ");
        Serial.println(count);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vFastTask, "Fast", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vMediumTask, "Medium", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vSlowTask, "Slow", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
