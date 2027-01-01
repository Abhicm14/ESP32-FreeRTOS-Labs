// Lab: Advanced 4c - Advanced Queue APIs (ESP32 + FreeRTOS)
// Concept: Concept 4c — xQueueCreateStatic(), xQueueOverwrite(), xQueueSendToFront(),
//          xQueueReset(), vQueueDelete(), xQueueSendFromISR(), xQueueReceiveFromISR()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

// Static storage for length-1 "latest value" mailbox queue (no heap used).
static StaticQueue_t latestQBuffer;
static uint8_t latestQStorage[sizeof(float)];
QueueHandle_t latestQ = NULL;

QueueHandle_t cmdQ = NULL;

void vDemoTask(void *pvParameter)
{
    (void)pvParameter;

    // 1. xQueueOverwrite(): length-1 mailbox always keeps ONLY the newest value.
    float t1 = 24.0f, t2 = 25.5f, outT = 0.0f;
    xQueueOverwrite(latestQ, &t1);
    xQueueOverwrite(latestQ, &t2); // Overwrites 24.0f!
    if (xQueueReceive(latestQ, &outT, 0) == pdTRUE)
    {
        Serial.print("xQueueOverwrite kept newest = ");
        Serial.println(outT, 1);
    }

    // 2. xQueueSendToFront(): urgent item jumps ahead of normal items.
    int normal = 1, urgent = 99, got = 0;
    xQueueSend(cmdQ, &normal, 0);
    xQueueSendToFront(cmdQ, &urgent, 0);
    if (xQueueReceive(cmdQ, &got, 0) == pdTRUE)
    {
        Serial.print("First out after SendToFront = ");
        Serial.println(got);
    }

    // 3. xQueueReset(): empty remaining items.
    xQueueReset(cmdQ);
    Serial.print("After Reset, waiting = ");
    Serial.println((unsigned long)uxQueueMessagesWaiting(cmdQ));

    // 4. FromISR APIs (demonstrated via self-contained helper pattern note):
    //    xQueueSendFromISR(q, &item, &woken);
    //    xQueueReceiveFromISR(q, &item, &woken);
    //    portYIELD_FROM_ISR(woken);
    //    (See 2c_interrupts_and_yield_from_isr and projects/03_button_interrupt_project
    //     for full hardware ISR usage.)

    // 5. vQueueDelete(): free heap-created queue once no task uses it.
    vQueueDelete(cmdQ);
    cmdQ = NULL;
    Serial.println("cmdQ deleted; demo complete (idling).");

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void setup()
{
    Serial.begin(115200);

    latestQ = xQueueCreateStatic(1, sizeof(float), latestQStorage, &latestQBuffer);
    cmdQ = xQueueCreate(5, sizeof(int));

    if (latestQ == NULL || cmdQ == NULL)
    {
        Serial.println("ERROR: Queue creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vDemoTask, "QueueDemo", 2048, NULL, 1, NULL);
}

void loop()
{
}
