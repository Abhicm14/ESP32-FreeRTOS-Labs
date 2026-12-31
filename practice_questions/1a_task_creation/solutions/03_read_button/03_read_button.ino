// Lab 1a Practice - Solution 03: Read a Button (ESP32 + FreeRTOS)
// Hardware: Pushbutton between GPIO 16 and 3.3V (INPUT_PULLDOWN)
// Serial Monitor: 115200 baud
// Status: Compiles with Arduino-ESP32 3.3.12 (not tested on hardware)

const int BUTTON_PIN = 16;

void vButtonTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (digitalRead(BUTTON_PIN) == HIGH)
        {
            Serial.println("Button PRESSED");
        }
        else
        {
            Serial.println("Button released");
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vButtonTask, "Button", 2048, NULL, 1, NULL);
}

void loop()
{
}
