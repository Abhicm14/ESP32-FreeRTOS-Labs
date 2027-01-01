// Project 03 - Interrupt-Driven Button Upgrade (ESP32 + FreeRTOS)
// Concept: Replaces polling button task with attachInterrupt() + IRAM_ATTR +
//          xQueueSendFromISR() + portYIELD_FROM_ISR() + software debounce
// Hardware: Pushbutton between GPIO 4 and 3.3V (INPUT_PULLDOWN); LED + resistor on GPIO 16
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int buttonPin = 4;
const int ledPin = 16;
const uint32_t DEBOUNCE_MS = 200;

QueueHandle_t pressQueue = NULL;
volatile uint32_t lastIsrMs = 0;
volatile uint32_t isrPressCount = 0;

void IRAM_ATTR onButtonISR()
{
    uint32_t now = pdTICKS_TO_MS(xTaskGetTickCountFromISR());
    if (now - lastIsrMs >= DEBOUNCE_MS)
    {
        lastIsrMs = now;
        uint32_t count = ++isrPressCount;

        BaseType_t woken = pdFALSE;
        xQueueSendFromISR(pressQueue, &count, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

void vButtonHandlerTask(void *pvParameter)
{
    (void)pvParameter;
    pinMode(ledPin, OUTPUT);
    bool ledState = false;
    uint32_t pressNum = 0;

    for (;;)
    {
        if (xQueueReceive(pressQueue, &pressNum, portMAX_DELAY) == pdTRUE)
        {
            ledState = !ledState;
            digitalWrite(ledPin, ledState);
            Serial.print("Button press #");
            Serial.print((unsigned long)pressNum);
            Serial.println(ledState ? " -> LED ON" : " -> LED OFF");
        }
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(buttonPin, INPUT_PULLDOWN);

    pressQueue = xQueueCreate(5, sizeof(uint32_t));
    if (pressQueue == NULL)
    {
        Serial.println("ERROR: Queue creation failed");
        return;
    }

    // Priority 2 so portYIELD_FROM_ISR() switches straight to the handler task.
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vButtonHandlerTask, "BtnHandler", 2048, NULL, 2, NULL, 1);

    // Hardware debounce (RC) is recommended alongside the software 200 ms guard.
    attachInterrupt(digitalPinToInterrupt(buttonPin), onButtonISR, RISING);
}

void loop()
{
}
