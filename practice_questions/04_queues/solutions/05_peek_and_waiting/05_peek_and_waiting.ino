// Practice 04_queues - 4b: Queue Peek & Messages Waiting
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t q = NULL;

void vProducer(void *pvParameter)
{
    (void)pvParameter;
    int v = 10;
    for (;;)
    {
        xQueueSend(q, &v, portMAX_DELAY);
        v += 10;
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void vInspector(void *pvParameter)
{
    (void)pvParameter;
    int item = 0;
    for (;;)
    {
        Serial.print("Waiting = ");
        Serial.println((unsigned long)uxQueueMessagesWaiting(q));
        if (xQueuePeek(q, &item, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("  Peeked (kept) = ");
            Serial.println(item);
        }
        if (xQueueReceive(q, &item, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("  Received (removed) = ");
            Serial.println(item);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    Serial.begin(115200);
    q = xQueueCreate(5, sizeof(int));
    if (q == NULL) return;
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vProducer, "Prod", 2048, NULL, 1, NULL);
    xTaskCreate(vInspector, "Insp", 2048, NULL, 1, NULL);
}

void loop()
{
}
