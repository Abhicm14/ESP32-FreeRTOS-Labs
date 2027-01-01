// Practice 07_interrupts_and_timers - Level 1: Periodic & One-Shot Software Timers
// Hardware: Standalone ESP32-DevKitC (onboard LED on GPIO 2, Serial: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int LED_PIN = 2;
TimerHandle_t blinkTimer = NULL;
TimerHandle_t doneTimer = NULL;

void onBlink(TimerHandle_t t)
{
    (void)t;
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    Serial.println("blink timer");
}

void onDone(TimerHandle_t t)
{
    (void)t;
    Serial.println("one-shot fired: stopping blink timer");
    xTimerStop(blinkTimer, 0);
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    blinkTimer = xTimerCreate("Blink", pdMS_TO_TICKS(500), pdTRUE, NULL, onBlink);
    doneTimer = xTimerCreate("Done", pdMS_TO_TICKS(3200), pdFALSE, NULL, onDone);
    if (blinkTimer == NULL || doneTimer == NULL) return;

    if (xTimerStart(blinkTimer, 0) != pdPASS) Serial.println("blinkTimer start failed");
    if (xTimerStart(doneTimer, 0) != pdPASS) Serial.println("doneTimer start failed");
}

void loop()
{
}
