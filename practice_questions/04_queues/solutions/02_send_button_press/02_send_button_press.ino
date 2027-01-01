// Practice 4a - Level 2: Send a Button Press Through a Queue
// Hardware: Pushbutton between GPIO 16 and 3.3V (INPUT_PULLDOWN)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int BUTTON_PIN = 16;
QueueHandle_t pressQueue = NULL;

void vButtonTask(void *pvParameter)
{
    (void)pvParameter;
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);
    bool prevPressed = false;
    int pressCount = 0;

    for (;;)
    {
        bool pressed = (digitalRead(BUTTON_PIN) == HIGH);
        if (pressed && !prevPressed)
        {
            pressCount++;
            xQueueSend(pressQueue, &pressCount, portMAX_DELAY);
        }
        prevPressed = pressed;
        vTaskDelay(pdMS_TO_TICKS(50)); // Polling period (no interrupts yet)
    }
}

void vLoggerTask(void *pvParameter)
{
    (void)pvParameter;
    int received = 0;

    for (;;)
    {
        if (xQueueReceive(pressQueue, &received, portMAX_DELAY) == pdTRUE)
        {
            Serial.print("Button press #");
            Serial.println(received);
        }
    }
}

void setup()
{
    Serial.begin(115200);
    pressQueue = xQueueCreate(5, sizeof(int));

    if (pressQueue == NULL)
    {
        Serial.println("ERROR: Queue creation failed");
        return;
    }

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreate(vButtonTask, "Button", 2048, NULL, 1, NULL);
    xTaskCreate(vLoggerTask, "Logger", 2048, NULL, 1, NULL);
}

void loop()
{
}
