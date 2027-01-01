// Practice 4a - Level 1: Send a Count Through a Queue
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t countQueue = NULL;

void vProducerTask(void *pvParameter)
{
    (void)pvParameter;
    int count = 0;

    for (;;)
    {
        xQueueSend(countQueue, &count, portMAX_DELAY);
        count++;
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vConsumerTask(void *pvParameter)
{
    (void)pvParameter;
    int received = 0;

    for (;;)
    {
        if (xQueueReceive(countQueue, &received, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Received: ");
            Serial.println(received);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    countQueue = xQueueCreate(5, sizeof(int));

    if (countQueue == NULL)
    {
        Serial.println("ERROR: Queue creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vProducerTask, "Producer", 2048, NULL, 1, NULL);
    xTaskCreate(vConsumerTask, "Consumer", 2048, NULL, 1, NULL);
}

void loop()
{
}
