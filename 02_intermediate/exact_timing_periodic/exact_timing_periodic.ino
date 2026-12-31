// Lab: Intermediate - Exact Periodic Timing APIs (ESP32 + FreeRTOS)
// Concept: xTaskGetTickCount(), vTaskDelay(), vTaskDelayUntil()

void vtimeTask(void *pvParameter)
{
    (void)pvParameter;

    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        Serial.println(xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(300));
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words). 2048 is safer with Serial.
    xTaskCreate(vtimeTask, "Exact Ticks", 2048, NULL, 1, NULL);
}

void loop()
{
}
