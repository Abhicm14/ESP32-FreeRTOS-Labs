// Lab 1a Practice - Solution 01: Print a Message (ESP32 + FreeRTOS)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiles with Arduino-ESP32 3.3.12 (not tested on hardware)

void vMessageTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        Serial.println("Hello from FreeRTOS task!");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vMessageTask, "Message", 2048, NULL, 1, NULL);
}

void loop()
{
}
