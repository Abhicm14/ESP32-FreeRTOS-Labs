// Lab: Intermediate 4b - Queue Peek & Messages Waiting (ESP32 + FreeRTOS)
// Concept: Concept 4b — xQueuePeek(), uxQueueMessagesWaiting()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t msgQueue = NULL;

void vProducerTask(void *pvParameter)
{
    (void)pvParameter;

    float value = 10.0f;

    for (;;)
    {
        xQueueSend(msgQueue, &value, portMAX_DELAY);
        value = value + 10.0f;
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vInspectorTask(void *pvParameter)
{
    (void)pvParameter;

    float value = 0.0f;

    for (;;)
    {
        UBaseType_t waiting = uxQueueMessagesWaiting(msgQueue);
        Serial.print("Waiting = ");
        Serial.println((unsigned long)waiting);

        if (xQueuePeek(msgQueue, &value, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Peek 1 (still in queue) = ");
            Serial.println(value, 1);
        }
        if (xQueuePeek(msgQueue, &value, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Peek 2 (same item)      = ");
            Serial.println(value, 1);
        }
        if (xQueueReceive(msgQueue, &value, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Removed with Receive    = ");
            Serial.println(value, 1);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    Serial.begin(115200);

    msgQueue = xQueueCreate(5, sizeof(float));

    if (msgQueue == NULL)
    {
        Serial.println("Queue Not Created Successfully");
    }
    else
    {
        // ESP32 FreeRTOS stack sizes are in BYTES (not words).
        xTaskCreate(vInspectorTask, "Inspector", 2048, NULL, 1, NULL);
        xTaskCreate(vProducerTask, "Producer", 2048, NULL, 1, NULL);
    }
}

void loop()
{
}
