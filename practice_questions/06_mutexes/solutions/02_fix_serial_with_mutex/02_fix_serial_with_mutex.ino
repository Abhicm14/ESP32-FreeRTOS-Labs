// Practice 6a - Level 2: Fix Serial Lines with a Mutex
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

SemaphoreHandle_t serialMutex = NULL;

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Task A: ");
            Serial.print("[1] ");
            Serial.print("[2] ");
            Serial.println("[3]");
            xSemaphoreGive(serialMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Task B: ");
            Serial.print("<1> ");
            Serial.print("<2> ");
            Serial.println("<3>");
            xSemaphoreGive(serialMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void setup()
{
    Serial.begin(115200);
    serialMutex = xSemaphoreCreateMutex();

    if (serialMutex == NULL)
    {
        Serial.println("ERROR: Mutex creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTaskA, "TaskA", 2048, NULL, 1, NULL, 0);
    xTaskCreatePinnedToCore(vTaskB, "TaskB", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
