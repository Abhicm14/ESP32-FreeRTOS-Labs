// Lab: Intermediate 02 - Task Control APIs (Suspend & Resume) (ESP32 + FreeRTOS)
// Source: https://ewsim.io/projects/136
// Concept: TaskHandle_t, vTaskSuspend(), vTaskResume(), vTaskDelayUntil()

TaskHandle_t loggerHandler;

void vloggingTask(void *pvParameter)
{
    (void)pvParameter;

    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        Serial.println("Logging....");
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(500));
    }
}

void vcontrolTask(void *pvParameter)
{
    (void)pvParameter;

    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(3000));
        vTaskSuspend(loggerHandler);
        Serial.println("Logging Paused...");
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(3000));
        vTaskResume(loggerHandler);
    }
}

void setup()
{
    Serial.begin(115200);

    xTaskCreate(vloggingTask, "Logging Task", 2048, NULL, 1, &loggerHandler);
    xTaskCreate(vcontrolTask, "Control Task", 2048, NULL, 1, NULL);
}

void loop()
{
}
