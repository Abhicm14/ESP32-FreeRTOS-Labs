// Lab: Intermediate 01 - Exact Timing APIs (ESP32 + FreeRTOS)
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

    xTaskCreate(vtimeTask, "Exact Ticks", 1024, NULL, 1, NULL);
}

void loop()
{
}
