// Lab: Basic 01 - Task Creation (ESP32 + FreeRTOS)
// Concept: xTaskCreate(), vTaskDelay(), pdMS_TO_TICKS()
// Hardware: LED on GPIO 4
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

    xTaskCreate(vLEDTask, "LED Task", 1024, NULL, 1, NULL);
}

void loop()
{
}
