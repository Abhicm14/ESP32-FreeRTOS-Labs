// Lab: Advanced 5c - Counting Semaphore & FromISR (ESP32 + FreeRTOS)
// Concept: Concept 5c — xSemaphoreCreateCounting(), xSemaphoreGiveFromISR(), vSemaphoreDelete()
// Hardware: Pushbutton between GPIO 4 and 3.3V (INPUT_PULLDOWN)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int buttonPin = 4;
SemaphoreHandle_t countingSem = NULL;

void IRAM_ATTR buttonISR()
{
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(countingSem, &woken);
    portYIELD_FROM_ISR(woken);
}

void vConsumerTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        if (xSemaphoreTake(countingSem, portMAX_DELAY) == pdTRUE)
        {
            UBaseType_t remaining = uxSemaphoreGetCount(countingSem);
            Serial.print("Handled 1 event | queued remaining = ");
            Serial.println((unsigned long)remaining);

            // Simulate slow handling so rapid presses accumulate in countingSem.
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(buttonPin, INPUT_PULLDOWN);

    // Max count = 5, initial count = 0 (starts empty).
    countingSem = xSemaphoreCreateCounting(5, 0);
    if (countingSem == NULL)
    {
        Serial.println("ERROR: Counting semaphore creation failed");
        return;
    }

    // Give once at boot as a quick self-test token so output appears immediately.
    // (In real apps you can omit this and call vSemaphoreDelete(countingSem)
    //  when tearing down a temporary semaphore no task references anymore.)
    xSemaphoreGive(countingSem);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vConsumerTask, "Consumer", 2048, NULL, 1, NULL, 1);

    // Debounce real mechanical buttons in hardware (RC) or software.
    attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, RISING);
}

void loop()
{
}
