// Lab: Advanced 2c - Hardware Interrupts & portYIELD_FROM_ISR (ESP32 + FreeRTOS)
// Concept: Concept 2c — attachInterrupt(), IRAM_ATTR, xSemaphoreGiveFromISR(), portYIELD_FROM_ISR()
// Hardware: Pushbutton between GPIO 4 and 3.3V (INPUT_PULLDOWN)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int buttonPin = 4;
SemaphoreHandle_t isrSem = NULL;

void IRAM_ATTR buttonISR()
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    // Never call Serial.print(), delay(), or normal xSemaphoreGive() inside an ISR!
    xSemaphoreGiveFromISR(isrSem, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void vHandlerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(isrSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("Button interrupt handled in task!");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(buttonPin, INPUT_PULLDOWN);

    isrSem = xSemaphoreCreateBinary();
    if (isrSem == NULL)
    {
        Serial.println("ERROR: Semaphore creation failed");
        return;
    }

    // Higher priority so portYIELD_FROM_ISR() switches straight to it.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vHandlerTask, "Handler", 2048, NULL, 2, NULL, 1);

    // Debounce real mechanical buttons in hardware (RC) or software.
    attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, RISING);
}

void loop()
{
}
