// Practice 5a - Level 4: Repeated Gives Collapse into One
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t syncSem = NULL;

void vGiverTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        for (int i = 1; i <= 3; i++)
        {
            xSemaphoreGive(syncSem);
            Serial.print("Give ");
            Serial.println(i);
        }
        vTaskDelay(pdMS_TO_TICKS(2500));
    }
}

void vTakerTask(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(syncSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("  Taker woke up!");
            // Sleep while the next burst of 3 gives occurs.
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    syncSem = xSemaphoreCreateBinary();

    if (syncSem == NULL)
    {
        Serial.println("ERROR: Semaphore creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vTakerTask, "Taker", 2048, NULL, 1, NULL);
    xTaskCreate(vGiverTask, "Giver", 2048, NULL, 1, NULL);
}

void loop()
{
}
