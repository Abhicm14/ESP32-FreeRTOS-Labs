// Practice 07_interrupts_and_timers - Level 2: Debounced Button ISR + Activity Timeout Timer
// Hardware: Pushbutton between GPIO 4 and 3.3V (INPUT_PULLDOWN)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int BTN_PIN = 4;
const uint32_t DEBOUNCE_MS = 200;

TimerHandle_t idleTimer = NULL;
volatile uint32_t lastMs = 0;

void onIdleTimeout(TimerHandle_t t)
{
    (void)t;
    Serial.println("No button press for 3 s -> idle timeout!");
}

void IRAM_ATTR onButtonISR()
{
    uint32_t now = pdTICKS_TO_MS(xTaskGetTickCountFromISR());
    if (now - lastMs >= DEBOUNCE_MS)
    {
        lastMs = now;
        BaseType_t woken = pdFALSE;
        xTimerResetFromISR(idleTimer, &woken);
        portYIELD_FROM_ISR(woken);
    }
}

void setup()
{
    Serial.begin(115200);
    pinMode(BTN_PIN, INPUT_PULLDOWN);

    idleTimer = xTimerCreate("Idle", pdMS_TO_TICKS(3000), pdFALSE, NULL, onIdleTimeout);
    if (idleTimer == NULL) return;
    if (xTimerStart(idleTimer, 0) != pdPASS) Serial.println("idleTimer start failed");

    attachInterrupt(digitalPinToInterrupt(BTN_PIN), onButtonISR, RISING);
}

void loop()
{
}
