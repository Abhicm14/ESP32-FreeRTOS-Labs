// Lab: Advanced - Task State Debugging (ESP32 + FreeRTOS)
// Concept: Concept 3 (Part 0) — eTaskGetState()
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

TaskHandle_t targetHandle = NULL;

const char *stateName(eTaskState st)
{
    switch (st)
    {
    case eRunning:   return "eRunning";
    case eReady:     return "eReady";
    case eBlocked:   return "eBlocked";
    case eSuspended: return "eSuspended";
    case eDeleted:   return "eDeleted";
    default:         return "eInvalid";
    }
}

void vTargetTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}

void vMonitorTask(void *pvParameter)
{
    (void)pvParameter;
    int step = 0;

    for (;;)
    {
        step++;
        if (step == 3)
        {
            vTaskSuspend(targetHandle);
            Serial.println("Suspended targetHandle");
        }
        else if (step == 6)
        {
            vTaskResume(targetHandle);
            Serial.println("Resumed targetHandle");
            step = 0;
        }

        eTaskState st = eTaskGetState(targetHandle);
        Serial.print("Target state = ");
        Serial.println(stateName(st));

        vTaskDelay(pdMS_TO_TICKS(700));
    }
}

void setup()
{
    Serial.begin(115200);
    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    xTaskCreatePinnedToCore(vTargetTask, "Target", 2048, NULL, 1, &targetHandle, 1);
    xTaskCreatePinnedToCore(vMonitorTask, "Monitor", 2048, NULL, 1, NULL, 1);
}

void loop()
{
}
