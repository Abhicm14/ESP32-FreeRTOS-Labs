// Practice 01_tasks - 1b/Time: Exact Periodic Delay (vTaskDelayUntil)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vPeriodicTask(void *pvParameter)
{
    (void)pvParameter;
    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        Serial.print("Tick = ");
        Serial.println((unsigned long)xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(200)); // Simulated work
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vPeriodicTask, "Periodic", 2048, NULL, 1, NULL);
}

void loop()
{
}
