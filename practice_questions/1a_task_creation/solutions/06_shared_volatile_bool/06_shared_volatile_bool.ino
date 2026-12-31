// Lab 1a Practice - Solution 06: Two Tasks Sharing a volatile bool (One Writer)
// Hardware: LED (+ resistor) on GPIO 4 to GND; pushbutton on GPIO 16 to 3.3V (INPUT_PULLDOWN)
// Status: Compiles with Arduino-ESP32 3.3.12 (not tested on hardware)

const int LED_PIN = 4;
const int BUTTON_PIN = 16;

// Single writer (vButtonTask) and single reader (vLedTask).
volatile bool buttonPressed = false;

void vButtonTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        buttonPressed = (digitalRead(BUTTON_PIN) == HIGH);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void vLedTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (buttonPressed)
        {
            digitalWrite(LED_PIN, HIGH);
        }
        else
        {
            digitalWrite(LED_PIN, LOW);
        }

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vButtonTask, "Button", 2048, NULL, 1, NULL);
    xTaskCreate(vLedTask, "LED", 2048, NULL, 1, NULL);
}

void loop()
{
}
