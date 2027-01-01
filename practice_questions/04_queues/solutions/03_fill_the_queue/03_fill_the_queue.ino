// Practice 4a - Level 3: Fill the Queue (Blocking Send)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t dataQueue = NULL;

void vFastProducer(void *pvParameter)
{
    (void)pvParameter;
    int value = 0;

    for (;;)
    {
        // Blocks once all 3 queue slots are full until the consumer frees a slot.
        if (xQueueSend(dataQueue, &value, portMAX_DELAY) == pdPASS)
        {
            Serial.print("Sent: ");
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
    dataQueue = xQueueCreate(3, sizeof(int)); // Small queue fills quickly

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
