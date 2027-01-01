// Practice 5a - Level 3: Two Signals, Two Tasks
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t semFast = NULL;
SemaphoreHandle_t semSlow = NULL;

void vTimerGiver(void *pvParameter)
{
    (void)pvParameter;
    int step = 0;

    for (;;)
    {
        xSemaphoreGive(semFast);
        step++;
        if (step % 3 == 0)
        {
            xSemaphoreGive(semSlow);
        }
        vTaskDelay(pdMS_TO_TICKS(600));
    }
}

void vFastHandler(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(semFast, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("FAST event");
        }
    }
}

void vSlowHandler(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(semSlow, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("  SLOW event");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    semFast = xSemaphoreCreateBinary();
    semSlow = xSemaphoreCreateBinary();

    if (semFast == NULL || semSlow == NULL)
    {
        Serial.println("ERROR: Semaphore creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vFastHandler, "FastH", 2048, NULL, 1, NULL);
    xTaskCreate(vSlowHandler, "SlowH", 2048, NULL, 1, NULL);
    xTaskCreate(vTimerGiver, "Giver", 2048, NULL, 1, NULL);
}

void loop()
{
}
