// Practice 02_context_switch - 2c: ISR Handoff with portYIELD_FROM_ISR
// Hardware: Pushbutton between GPIO 4 and 3.3V (INPUT_PULLDOWN)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int BTN_PIN = 4;
SemaphoreHandle_t btnSem = NULL;

void IRAM_ATTR onBtnISR()
{
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(btnSem, &woken);
    portYIELD_FROM_ISR(woken);
}

void vHandler(void *pvParameter)
{
    (void)pvParameter;
    for (;;)
    {
        if (xSemaphoreTake(btnSem, portMAX_DELAY) == pdTRUE)
        {
            Serial.println("ISR woke handler immediately!");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(BTN_PIN, INPUT_PULLDOWN);
    btnSem = xSemaphoreCreateBinary();
    if (btnSem == NULL) return;

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vHandler, "Handler", 2048, NULL, 2, NULL, 1);
    attachInterrupt(digitalPinToInterrupt(BTN_PIN), onBtnISR, RISING);
}

void loop()
{
}
