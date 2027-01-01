// Practice 6a - Level 4: Protect Two Related Values Together
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

float sharedTemp = 20.0f;
float sharedHum = 40.0f; // Invariant: sharedHum == sharedTemp * 2.0f
SemaphoreHandle_t dataMutex = NULL;

void vWriterTask(void *pvParameter)
{
    (void)pvParameter;
    float t = 20.0f;

    for (;;)
    {
        t = t + 1.0f;
        if (t > 35.0f) t = 20.0f;

        if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE)
        {
            sharedTemp = t;
            sharedHum = t * 2.0f; // Update BOTH values under one lock!
            xSemaphoreGive(dataMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void vReaderTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        float tCopy = 0.0f;
        float hCopy = 0.0f;
        bool got = false;

        if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE)
        {
            tCopy = sharedTemp;
            hCopy = sharedHum; // Copy BOTH values under the same lock!
            xSemaphoreGive(dataMutex);
            got = true;
        }

        if (got)
        {
            Serial.print("temp=");
            Serial.print(tCopy, 1);
            Serial.print("  hum=");
            Serial.println(hCopy, 1);
        }
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void setup()
{
    Serial.begin(115200);
    dataMutex = xSemaphoreCreateMutex();

    if (dataMutex == NULL)
    {
        Serial.println("ERROR: Mutex creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vWriterTask, "Writer", 2048, NULL, 1, NULL, 0);
    xTaskCreatePinnedToCore(vReaderTask, "Reader", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
