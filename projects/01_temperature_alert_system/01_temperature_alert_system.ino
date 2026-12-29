// Project 01 - FreeRTOS Temperature Alert System on ESP32
// Hardware:
//   - DHT11 data pin -> GPIO 13
//   - Alert LED      -> GPIO 16
//   - Mute Button    -> GPIO 4 (INPUT_PULLDOWN)
// FreeRTOS Primitives: Queue, Binary Semaphore, Mutex, vTaskDelayUntil

#include <DHT.h>

int LED = 16;
int button = 4;
int dht = 13;

QueueHandle_t tempQueue;
SemaphoreHandle_t buttonSem;
SemaphoreHandle_t dataMutex;

DHT sensor(13, DHT11);

float sharedTemp = 0;
bool mute = false;

void vsensorTask(void *pvParameter)
{
    (void)pvParameter;

    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        float temp = sensor.readTemperature();
        if (isnan(temp))
        {
            Serial.println("Sensor Error");
        }
        else
        {
            xSemaphoreTake(dataMutex, portMAX_DELAY);
            sharedTemp = temp;
            xSemaphoreGive(dataMutex);
            Serial.print("Temperature = ");
            Serial.println(temp);
            if (xQueueSend(tempQueue, &temp, pdMS_TO_TICKS(100)) != pdPASS)
            {
                Serial.println("Queue send failed");
            }
        }
        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(2000));
    }
}

void valertTask(void *pvParameter)
{
    (void)pvParameter;

    float temp = 0;
    bool ledState = false;
    int slowCount = 0;
    bool muted = false;

    for (;;)
    {
        BaseType_t got = xQueueReceive(tempQueue, &temp, pdMS_TO_TICKS(200));
        xSemaphoreTake(dataMutex, portMAX_DELAY);
        muted = mute;
        xSemaphoreGive(dataMutex);

        if (got == pdTRUE)
        {
            Serial.print("Alert: Temperature = ");
            Serial.print(temp);
            Serial.print("  Mute = ");
            Serial.println(muted ? "ON" : "OFF");
        }

        if (muted)
        {
            digitalWrite(LED, LOW);
            ledState = false;
            slowCount = 0;
        }
        else if (temp >= 30)
        {
            ledState = !ledState;
            digitalWrite(LED, ledState);
            slowCount = 0;
        }
        else if (temp >= 25)
        {
            slowCount++;
            if (slowCount >= 5)
            {
                ledState = !ledState;
                digitalWrite(LED, ledState);
                slowCount = 0;
            }
        }
        else
        {
            digitalWrite(LED, LOW);
            ledState = false;
            slowCount = 0;
        }
    }
}

void vbuttonTask(void *pvParameter)
{
    (void)pvParameter;

    bool lastState = LOW;
    bool currentState;

    for (;;)
    {
        currentState = digitalRead(button);

        if (currentState == HIGH && lastState == LOW)
        {
            xSemaphoreGive(buttonSem);
        }
        lastState = currentState;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void vmuteTask(void *pvParameter)
{
    (void)pvParameter;

    for (;;)
    {
        xSemaphoreTake(buttonSem, portMAX_DELAY);
        xSemaphoreTake(dataMutex, portMAX_DELAY);
        mute = !mute;
        xSemaphoreGive(dataMutex);

        if (mute == HIGH)
        {
            Serial.println("Mute is ON");
        }
        else
        {
            Serial.println("Mute is OFF");
        }
    }
}

void setup()
{
    Serial.begin(115200);

    sensor.begin();

    pinMode(LED, OUTPUT);
    pinMode(button, INPUT_PULLDOWN);

    buttonSem = xSemaphoreCreateBinary();
    dataMutex = xSemaphoreCreateMutex();
    tempQueue = xQueueCreate(5, sizeof(float));

    if (buttonSem == NULL || dataMutex == NULL || tempQueue == NULL)
    {
        Serial.println("Either Queue,Semaphore or Mutex Not Created successfully");
        if (buttonSem == NULL)
        {
            Serial.println("Semaphore Not Created Successfully");
        }
        else if (dataMutex == NULL)
        {
            Serial.println("Mutex is Not Created Successfully");
        }
        else
        {
            Serial.println("Queue is Not Created Successfully");
        }
    }
    else
    {
        xTaskCreate(vbuttonTask, "Button", 2048, NULL, 3, NULL);
        xTaskCreate(vmuteTask, "Mute", 2048, NULL, 2, NULL);
        xTaskCreate(vsensorTask, "Sensor", 2048, NULL, 2, NULL);
        xTaskCreate(valertTask, "Alert LED", 3072, NULL, 2, NULL);
    }
}

void loop()
{
}
