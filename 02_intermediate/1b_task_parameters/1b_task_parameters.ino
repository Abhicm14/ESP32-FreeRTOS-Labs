// Lab: Intermediate 1b - Reusing One Task Function with pvParameters (ESP32 + FreeRTOS)
// Hardware: LED1 on GPIO 2, LED2 on GPIO 4

uint8_t led1Pin = 2;
uint8_t led2Pin = 4;

void vLED_Task(void *pvParameter);

void setup()
{
    pinMode(led1Pin, OUTPUT);
    pinMode(led2Pin, OUTPUT);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(
        vLED_Task,
        "TASK A",
        2048,
        (void *)led1Pin,
        1,
        NULL
    );

    xTaskCreate(
        vLED_Task,
        "TASK B",
        2048,
        (void *)led2Pin,
        1,
        NULL
    );
}

void loop()
{
}

void vLED_Task(void *pvParameter)
{
    int pin = (int)pvParameter;

    for (;;)
    {
        digitalWrite(pin, HIGH);
        vTaskDelay(pdMS_TO_TICKS(500));
        digitalWrite(pin, LOW);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
