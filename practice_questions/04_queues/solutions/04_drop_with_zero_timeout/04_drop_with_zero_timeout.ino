// Practice 4a - Level 4: Drop Items Using Zero Timeout
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t dataQueue = NULL;

void vFastProducer(void *pvParameter)
{
    (void)pvParameter;
    int value = 0;

    for (;;)
    {
        // Timeout 0: never block when queue is full; drop and report immediately.
        if (xQueueSend(dataQueue, &value, 0) == pdPASS)
        {
            Serial.print("Sent: ");
            Serial.println(value);
        }
        else
        {
            Serial.print("Dropped: ");
            Serial.println(value);
        }
        value++;
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void vSlowConsumer(void *pvParameter)
{
    (void)pvParameter;
    int received = 0;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        if (xQueueReceive(dataQueue, &received, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("  Received: ");
            Serial.println(received);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    dataQueue = xQueueCreate(3, sizeof(int));

    if (dataQueue == NULL)
    {
        Serial.println("ERROR: Queue creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vFastProducer, "FastProd", 2048, NULL, 1, NULL);
    xTaskCreate(vSlowConsumer, "SlowCons", 2048, NULL, 1, NULL);
}

void loop()
{
}
