// Lab: Software Timers (ESP32 + FreeRTOS)
// Concept: Part 6 — xTimerCreate(), xTimerStart(), xTimerStop(), xTimerReset(), xTimerChangePeriod()
// Hardware: Standalone ESP32-DevKitC (onboard LED on GPIO 2, Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int LED_PIN = 2;
TimerHandle_t ledTimer = NULL;
TimerHandle_t oneShotTimer = NULL;
int toggleCount = 0;

void vLedTimerCallback(TimerHandle_t xTimer)
{
    (void)xTimer;
    // Never block (no vTaskDelay / portMAX_DELAY) inside a software timer callback!
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    toggleCount++;
    Serial.print("LED timer tick #");
    Serial.println(toggleCount);

    // Speed up once after 5 toggles to demonstrate xTimerChangePeriod().
    if (toggleCount == 5)
    {
        xTimerChangePeriod(ledTimer, pdMS_TO_TICKS(300), 0);
        Serial.println("Period changed to 300 ms");
    }
    else if (toggleCount == 10)
    {
        xTimerStop(ledTimer, 0);
        Serial.println("LED timer stopped; resetting one-shot.");
        xTimerReset(oneShotTimer, 0);
    }
}

void vOneShotCallback(TimerHandle_t xTimer)
{
    (void)xTimer;
    Serial.println("One-shot timer fired once!");
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    ledTimer = xTimerCreate("LedTimer", pdMS_TO_TICKS(500), pdTRUE, (void *)0, vLedTimerCallback);
    oneShotTimer = xTimerCreate("OneShot", pdMS_TO_TICKS(1500), pdFALSE, (void *)1, vOneShotCallback);

    if (ledTimer == NULL || oneShotTimer == NULL)
    {
        Serial.println("ERROR: Timer creation failed");
        return;
    }

    if (xTimerStart(ledTimer, 0) != pdPASS)
    {
        Serial.println("ERROR: ledTimer start failed");
    }
}

void loop()
{
}
