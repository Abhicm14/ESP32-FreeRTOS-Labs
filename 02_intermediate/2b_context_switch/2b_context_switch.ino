// Lab: Intermediate 2b - Context Switch Block Points (ESP32 + FreeRTOS)
// Concept: Blocking calls trigger task switches automatically (no polling)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)

QueueHandle_t tempQueue;

void vSensorTask(void *pvParameter)
{
    (void)pvParameter;
    float temp = 24.0;

    for (;;)
    {
        Serial.print("Sensor sends: ");
        Serial.println(temp);

        xQueueSend(tempQueue, &temp, portMAX_DELAY); // Switch point 1
        temp = temp + 0.5;
        vTaskDelay(pdMS_TO_TICKS(1000));             // Switch point 2
    }
}

void vDisplayTask(void *pvParameter)
{
    (void)pvParameter;
    float temp = 0.0;

    for (;;)
    {
        // Switch point 3: sleeps with 0% CPU until Sensor sends data
        if (xQueueReceive(tempQueue, &temp, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Display wakes: ");
            Serial.println(temp);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    tempQueue = xQueueCreate(5, sizeof(float));

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    // Pinned to Core 1 so both tasks share one CPU core.
    // Priority 2 > 1 guarantees Display preempts Sensor right inside xQueueSend().
    xTaskCreatePinnedToCore(vSensorTask, "Sensor", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vDisplayTask, "Display", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
