// Lab: Basic 6a Demo - Dual-Core Race Condition (With vs Without Mutex)
// Concept: Shows WHY a mutex is needed when two cores update one shared counter.
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Passed on ESP32-D0WD-V3 (Arduino-ESP32 3.3.12); 5 runs without mutex: 101118-101184, with mutex: 200000 every run.

const uint32_t INCREMENTS_PER_TASK = 100000;
const uint32_t EXPECTED_TOTAL = INCREMENTS_PER_TASK * 2;

volatile uint32_t unsafeCounter = 0;
volatile uint32_t safeCounter = 0;

SemaphoreHandle_t counterMutex = NULL;
SemaphoreHandle_t doneSem = NULL; // Counting semaphore: 2 tasks signal completion

void vUnsafeIncrementTask(void *pvParameter)
{
    (void)pvParameter;

    for (uint32_t i = 0; i < INCREMENTS_PER_TASK; i++)
    {
        // NO mutex: read-modify-write can overlap across Core 0 and Core 1
        unsafeCounter = unsafeCounter + 1;
    }

    xSemaphoreGive(doneSem);
    vTaskDelete(NULL);
}

void vSafeIncrementTask(void *pvParameter)
{
    (void)pvParameter;

    for (uint32_t i = 0; i < INCREMENTS_PER_TASK; i++)
    {
        if (xSemaphoreTake(counterMutex, portMAX_DELAY) == pdTRUE)
        {
            safeCounter = safeCounter + 1;
            xSemaphoreGive(counterMutex);
        }
    }

    xSemaphoreGive(doneSem);
    vTaskDelete(NULL);
}

void setup()
{
    Serial.begin(115200);
    delay(200);

    counterMutex = xSemaphoreCreateMutex();
    doneSem = xSemaphoreCreateCounting(2, 0);

    if (counterMutex == NULL || doneSem == NULL)
    {
        Serial.println("ERROR: Failed to create semaphore or mutex");
        return;
    }

    Serial.println("Dual-Core Mutex Race Demo (Core 0 + Core 1)");
    Serial.print("Expected total: ");
    Serial.println(EXPECTED_TOTAL);

    // Phase 1: WITHOUT mutex (pinned to Core 0 and Core 1)
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    unsafeCounter = 0;
    BaseType_t ok0 = xTaskCreatePinnedToCore(vUnsafeIncrementTask, "UnsafeC0", 2048, NULL, 1, NULL, 0);
    BaseType_t ok1 = xTaskCreatePinnedToCore(vUnsafeIncrementTask, "UnsafeC1", 2048, NULL, 1, NULL, 1);

    if (ok0 == pdPASS && ok1 == pdPASS)
    {
        // Wait until BOTH tasks finish before printing the total
        xSemaphoreTake(doneSem, portMAX_DELAY);
        xSemaphoreTake(doneSem, portMAX_DELAY);

        Serial.print("WITHOUT mutex total: ");
        Serial.println(unsafeCounter);
    }
    else
    {
        Serial.println("ERROR: Failed to create unsafe tasks");
        return;
    }

    // Phase 2: WITH mutex (pinned to Core 0 and Core 1)
    safeCounter = 0;
    ok0 = xTaskCreatePinnedToCore(vSafeIncrementTask, "SafeC0", 2048, NULL, 1, NULL, 0);
    ok1 = xTaskCreatePinnedToCore(vSafeIncrementTask, "SafeC1", 2048, NULL, 1, NULL, 1);

    if (ok0 == pdPASS && ok1 == pdPASS)
    {
        // Wait until BOTH tasks finish before printing the total
        xSemaphoreTake(doneSem, portMAX_DELAY);
        xSemaphoreTake(doneSem, portMAX_DELAY);

        Serial.print("WITH mutex total:    ");
        Serial.println(safeCounter);
    }
    else
    {
        Serial.println("ERROR: Failed to create safe tasks");
    }
}

void loop()
{
}
