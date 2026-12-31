// Lab: Basic 1a - Task Creation (ESP32 + FreeRTOS)
// Concept: xTaskCreate(), vTaskDelay(), pdMS_TO_TICKS()
// Hardware: LED on GPIO 4
// Status: Tested on ESP32-D0WD-V3 (Arduino-ESP32 3.3.12): Serial passed;
//         LED blink checked on onboard GPIO 2 in a temporary copy; external GPIO 4 NOT tested.
int LEDPin = 4;

void vLEDTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {

        digitalWrite(LEDPin, HIGH);
        Serial.println("LED ON");
        vTaskDelay(pdMS_TO_TICKS(500));
        digitalWrite(LEDPin, LOW);
        Serial.println("LED OFF");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void setup()
{
    pinMode(LEDPin, OUTPUT);

    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words). 2048 is safer with Serial.
    xTaskCreate(vLEDTask, "LED Task", 2048, NULL, 1, NULL);
}

void loop()
{
}
