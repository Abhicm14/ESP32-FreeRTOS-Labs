// Practice 04_queues - 4c: Static Queue Overwrite & SendToFront
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

static StaticQueue_t latestBuf;
static uint8_t latestStorage[sizeof(int)];
QueueHandle_t latestQ = NULL;
QueueHandle_t cmdQ = NULL;

void vDemo(void *pvParameter)
{
    (void)pvParameter;
    int a = 100, b = 200, out = 0;
    xQueueOverwrite(latestQ, &a);
    xQueueOverwrite(latestQ, &b); // Replaces 100 with 200
    if (xQueueReceive(latestQ, &out, 0) == pdTRUE)
    {
        Serial.print("Latest mailbox value = ");
        Serial.println(out);
    }

    int normal = 1, urgent = 99;
    xQueueSend(cmdQ, &normal, 0);
    xQueueSendToFront(cmdQ, &urgent, 0);
    while (xQueueReceive(cmdQ, &out, 0) == pdTRUE)
    {
        Serial.print("cmdQ item = ");
        Serial.println(out);
    }

    xQueueReset(cmdQ);
    for (;;) vTaskDelay(pdMS_TO_TICKS(5000));
}

void setup()
{
    Serial.begin(115200);
    latestQ = xQueueCreateStatic(1, sizeof(int), latestStorage, &latestBuf);
    cmdQ = xQueueCreate(4, sizeof(int));
    if (latestQ == NULL || cmdQ == NULL) return;
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vDemo, "Demo", 2048, NULL, 1, NULL);
}

void loop()
{
}
