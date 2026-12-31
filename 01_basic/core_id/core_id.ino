// Lab: Basic - Core ID Identification (ESP32 + FreeRTOS)
// Concept: xPortGetCoreID() (Arduino's getCoreID() gives the same result on ESP32)
// Hardware: Standalone ESP32-DevKitC (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

void vCorePrintTask(void *pvParameter)
{
    const char *label = (const char *)pvParameter;

    for (;;)
    {
        // On ESP32 Arduino, xPortGetCoreID() and getCoreID() return the same core (0 or 1).
        int core = xPortGetCoreID();

        Serial.print(label);
        Serial.print(" running on Core ");
        Serial.println(core);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    Serial.begin(115200);

    // ESP32 FreeRTOS stack sizes are in BYTES (not words).
    // Created UNPINNED with xTaskCreate() so the scheduler chooses a core.
    xTaskCreate(vCorePrintTask, "Task1", 2048, (void *)"Task 1", 1, NULL);
    xTaskCreate(vCorePrintTask, "Task2", 2048, (void *)"Task 2", 1, NULL);
}

void loop()
{
}
