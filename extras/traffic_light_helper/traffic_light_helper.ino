// Lab: Basic - Traffic Light with Helper Function (ESP32 + FreeRTOS)
// Hardware: Green LED on GPIO 4, Yellow LED on GPIO 2, Red LED on GPIO 5
// Concept: Clean helper function taking 3 LED states called from a FreeRTOS task

int greenLED = 4;
int yellowLED = 2;
int redLED = 5;

void setTrafficLights(int greenState, int yellowState, int redState)
{
    digitalWrite(greenLED, greenState);
    digitalWrite(yellowLED, yellowState);
    digitalWrite(redLED, redState);
}

void vTrafficTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        setTrafficLights(HIGH, LOW, LOW);   // Green ON
        vTaskDelay(pdMS_TO_TICKS(3000));

        setTrafficLights(LOW, HIGH, LOW);   // Yellow ON
        vTaskDelay(pdMS_TO_TICKS(1000));

        setTrafficLights(LOW, LOW, HIGH);   // Red ON
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

void setup()
{
    pinMode(greenLED, OUTPUT);
    pinMode(yellowLED, OUTPUT);
    pinMode(redLED, OUTPUT);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(
        vTrafficTask,
        "Traffic Light",
        2048,
        NULL,
        1,
        NULL
    );
}

void loop()
{
}
