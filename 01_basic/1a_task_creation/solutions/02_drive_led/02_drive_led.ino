// Lab 1a Practice - Solution 02: Drive an LED (ESP32 + FreeRTOS)
// Hardware: LED (+ resistor) on GPIO 4 to GND
// Status: Compiles with Arduino-ESP32 3.3.12 (not tested on hardware)

const int LED_PIN = 4;

void vBlinkTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        digitalWrite(LED_PIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));

        digitalWrite(LED_PIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    pinMode(LED_PIN, OUTPUT);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vBlinkTask, "Blink", 2048, NULL, 1, NULL);
}

void loop()
{
}
