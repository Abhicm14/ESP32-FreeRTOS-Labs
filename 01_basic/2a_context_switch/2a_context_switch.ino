// Lab: Basic 2a - Context Switch (ESP32 + FreeRTOS)
// Concept: Kernel saves & restores each task's state (registers + stack)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)

void vTaskA(void *pvParameter)
{
    (void)pvParameter;
    int countA = 0; // Stored on Task A's private stack

    for (;;)
    {
        countA++;
        Serial.print("Task A: ");
        Serial.println(countA);
        vTaskDelay(pdMS_TO_TICKS(100)); // Switch point
    }
}

void vTaskB(void *pvParameter)
{
    (void)pvParameter;
    int countB = 0; // Stored on Task B's private stack

    for (;;)
    {
        countB++;
        Serial.print("Task B: ");
        Serial.println(countB);
        vTaskDelay(pdMS_TO_TICKS(300)); // Switch point
    }
}

void setup()
{
    Serial.begin(115200);
    xTaskCreate(vTaskA, "TaskA", 2048, NULL, 1, NULL);
    xTaskCreate(vTaskB, "TaskB", 2048, NULL, 1, NULL);
}

void loop()
{
}
