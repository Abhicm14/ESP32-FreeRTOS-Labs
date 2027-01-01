// Practice 01_tasks - 1b: Reuse One Task with pvParameters
// Hardware: LEDs on GPIO 2 and GPIO 4 (Serial Monitor optional)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vBlinkPin(void *pvParameter)
{
    int pin = (int)pvParameter;
    pinMode(pin, OUTPUT);

    for (;;)
    {
        digitalWrite(pin, HIGH);
        vTaskDelay(pdMS_TO_TICKS(400));
        digitalWrite(pin, LOW);
        vTaskDelay(pdMS_TO_TICKS(400));
    }
}

void setup()
{
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vBlinkPin, "Led2", 2048, (void *)2, 1, NULL);
    xTaskCreate(vBlinkPin, "Led4", 2048, (void *)4, 1, NULL);
}

void loop()
{
}
