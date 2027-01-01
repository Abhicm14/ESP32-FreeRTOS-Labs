// Practice 02_context_switch - 2b: Instant Switch at Blocking Queue Call
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

QueueHandle_t valQ = NULL;

void vSender(void *pvParameter)
{
    (void)pvParameter;
    int n = 1;
    for (;;)
    {
        Serial.print("Sender sending ");
        Serial.println(n);
        xQueueSend(valQ, &n, portMAX_DELAY); // Switch point: wakes prio-2 Receiver immediately!
        n++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vReceiver(void *pvParameter)
{
    (void)pvParameter;
    int rx = 0;
    for (;;)
    {
        if (xQueueReceive(valQ, &rx, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("  Receiver woke immediately with ");
            Serial.println(rx);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    valQ = xQueueCreate(4, sizeof(int));
    if (valQ == NULL) return;

    // Pinned to Core 1 with Receiver (prio 2) > Sender (prio 1).
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vSender, "Sender", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vReceiver, "Receiver", 2048, NULL, 2, NULL, 1);
}

void loop()
{
}
