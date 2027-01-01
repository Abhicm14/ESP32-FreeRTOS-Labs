// Practice 5a - Level 2: Signal from a Button (Polling)
// Hardware: Pushbutton on GPIO 16 -> 3.3V (INPUT_PULLDOWN); LED + resistor on GPIO 4 -> GND
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int BUTTON_PIN = 16;
const int LED_PIN = 4;

SemaphoreHandle_t buttonSem = NULL;

void vButtonTask(void *pvParameter)
{
    (void)pvParameter;
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);
    bool prevPressed = false;

    for (;;)
    {
        bool pressed = (digitalRead(BUTTON_PIN) == HIGH);
        if (pressed && !prevPressed)
        {
            xSemaphoreGive(buttonSem);
        }
        prevPressed = pressed;
        vTaskDelay(pdMS_TO_TICKS(50)); // Polling period (no interrupts yet)
    }
}

void vLedTask(void *pvParameter)
{
    (void)pvParameter;
    pinMode(LED_PIN, OUTPUT);

    for (;;)
    {
        if (xSemaphoreTake(buttonSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Blink triggered!");
            digitalWrite(LED_PIN, HIGH);
            vTaskDelay(pdMS_TO_TICKS(200));
            digitalWrite(LED_PIN, LOW);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    buttonSem = xSemaphoreCreateBinary();

    if (buttonSem == NULL)
    {
        Serial.println("ERROR: Semaphore creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vLedTask, "Led", 2048, NULL, 1, NULL);
    xTaskCreate(vButtonTask, "Button", 2048, NULL, 1, NULL);
}

void loop()
{
}
