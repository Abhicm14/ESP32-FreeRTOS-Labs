// Lab: Foundation 02 - Traffic Light Timing Sequence (ESP32 + FreeRTOS)
// Hardware: Green LED on GPIO 4, Yellow LED on GPIO 2, Red LED on GPIO 5

int greenLED = 4;
int redLED = 5;
int yellowLED = 2;

void vTrafficTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        digitalWrite(greenLED, HIGH);
        digitalWrite(yellowLED, LOW);
        digitalWrite(redLED, LOW);
        vTaskDelay(pdMS_TO_TICKS(3000));

        digitalWrite(greenLED, LOW);
        digitalWrite(yellowLED, HIGH);
        digitalWrite(redLED, LOW);
        vTaskDelay(pdMS_TO_TICKS(1000));

        digitalWrite(greenLED, LOW);
        digitalWrite(yellowLED, LOW);
        digitalWrite(redLED, HIGH);
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void setup()
{
    pinMode(greenLED, OUTPUT);
    pinMode(redLED, OUTPUT);
    pinMode(yellowLED, OUTPUT);

    xTaskCreate(
        vTrafficTask,
        "Traffic Light",
        1024,
        NULL,
        1,
        NULL
    );
}

void loop()
{
}
