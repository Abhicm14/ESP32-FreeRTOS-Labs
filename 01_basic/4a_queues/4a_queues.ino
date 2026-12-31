// Lab: Basic 4a - Queues (ESP32 + FreeRTOS)
// Concept: xQueueCreate(), xQueueSend(), xQueueReceive()
// Status: Passed on ESP32-D0WD-V3 (Arduino-ESP32 3.3.12); values arrived in order.

QueueHandle_t dataQueue = NULL;

void vProducerTask(void *pvParameter)
{
    (void)pvParameter;
    int value = 0;

    for (;;)
    {
        xQueueSend(dataQueue, &value, portMAX_DELAY);
        value++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vConsumerTask(void *pvParameter)
{
    (void)pvParameter;
    int received = 0;

    for (;;)
    {
        if (xQueueReceive(dataQueue, &received, portMAX_DELAY) == pdPASS)
        {
            Serial.print("Received : ");
            Serial.println(received);
        }
    }
}

void setup()
{
    Serial.begin(115200);

    dataQueue = xQueueCreate(5, sizeof(int));

    if (dataQueue == NULL)
    {
        Serial.println("Queue is Not Created Successfully");
    }
    else
    {
        Serial.println("Queue is Created Successfully");
        // ESP32 FreeRTOS stack sizes are in BYTES (not words).
        xTaskCreate(vProducerTask, "Producer", 2048, NULL, 1, NULL);
        xTaskCreate(vConsumerTask, "Consumer", 2048, NULL, 1, NULL);
    }
}

void loop()
{
}
