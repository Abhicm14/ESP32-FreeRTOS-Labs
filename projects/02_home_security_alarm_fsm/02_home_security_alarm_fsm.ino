// Project 02 - Home Security Alarm System (ESP32 + FreeRTOS)
// Hardware:
//   - PIR Motion Sensor -> GPIO 13
//   - Arm/Disarm Button -> GPIO 4 (INPUT_PULLDOWN)
//   - Status LED        -> GPIO 16
//   - Buzzer            -> GPIO 17
// FreeRTOS Primitives: 3-state FSM, Queue, Binary Semaphore, Mutex

int pirPin = 13;
int button = 4;
int LED = 16;
int buzzer = 17;

#define MODE_DISARMED 0
#define MODE_ARMED 1
#define MODE_TRIGGERED 2

#define EV_ARMED 1
#define EV_DISARMED 2
#define EV_MOTION_IGNORED 3
#define EV_ALARM_START 4
#define EV_ALARM_STOP 5

QueueHandle_t eventQueue;
SemaphoreHandle_t motionSem;
SemaphoreHandle_t dataMutex;

int mode = MODE_DISARMED;

void vmotionTask(void *pvParameter)
{
    (void)pvParameter;

    bool lastState = LOW;
    int currentState;

    for (;;)
    {
        currentState = digitalRead(pirPin);
        if (currentState == HIGH && lastState == LOW)
        {
            xSemaphoreGive(motionSem);
        }
        lastState = currentState;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void vbuttonTask(void *pvParameter)
{
    (void)pvParameter;

    bool lastState = LOW;
    int currentState;

    for (;;)
    {
        currentState = digitalRead(button);

        if (currentState == HIGH && lastState == LOW)
        {
            int ev;

            xSemaphoreTake(dataMutex, portMAX_DELAY);

            if (mode == MODE_DISARMED)
            {
                mode = MODE_ARMED;
                ev = EV_ARMED;
            }
            else if (mode == MODE_ARMED)
            {
                mode = MODE_DISARMED;
                ev = EV_DISARMED;
            }
            else
            {
                mode = MODE_DISARMED;
                ev = EV_ALARM_STOP;
            }

            xSemaphoreGive(dataMutex);
            xQueueSend(eventQueue, &ev, pdMS_TO_TICKS(100));
        }

        lastState = currentState;
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void valarmTask(void *pvParameter)
{
    (void)pvParameter;

    bool ledState = false;
    int slowCount = 0;

    for (;;)
    {
        BaseType_t got = xSemaphoreTake(motionSem, pdMS_TO_TICKS(200));

        int curMode;
        bool alarmStarted = false;
        bool motionIgnored = false;

        // Check and update mode atomically under one mutex lock so a button
        // disarm between check and write cannot be overwritten.
        xSemaphoreTake(dataMutex, portMAX_DELAY);
        if (got == pdTRUE)
        {
            if (mode == MODE_ARMED)
            {
                mode = MODE_TRIGGERED;
                alarmStarted = true;
            }
            else if (mode == MODE_DISARMED)
            {
                motionIgnored = true;
            }
        }
        curMode = mode;
        xSemaphoreGive(dataMutex);

        // Send queue events after releasing the mutex so we never block while holding it.
        if (alarmStarted)
        {
            int ev = EV_ALARM_START;
            xQueueSend(eventQueue, &ev, pdMS_TO_TICKS(100));
        }
        else if (motionIgnored)
        {
            int ev = EV_MOTION_IGNORED;
            xQueueSend(eventQueue, &ev, pdMS_TO_TICKS(100));
        }

        if (curMode == MODE_DISARMED)
        {
            digitalWrite(buzzer, LOW);
            slowCount++;
            if (slowCount >= 5)
            {
                ledState = !ledState;
                digitalWrite(LED, ledState);
                slowCount = 0;
            }
        }
        else if (curMode == MODE_ARMED)
        {
            digitalWrite(LED, HIGH);
            digitalWrite(buzzer, LOW);
            ledState = true;
            slowCount = 0;
        }
        else
        {
            ledState = !ledState;
            digitalWrite(LED, ledState);
            digitalWrite(buzzer, ledState);
            slowCount = 0;
        }
    }
}

void vloggerTask(void *pvParameter)
{
    (void)pvParameter;

    int code;

    for (;;)
    {
        xQueueReceive(eventQueue, &code, portMAX_DELAY);

        switch (code)
        {
        case EV_ARMED:
            Serial.println("System ARMED");
            break;
        case EV_DISARMED:
            Serial.println("System DISARMED");
            break;
        case EV_MOTION_IGNORED:
            Serial.println("Motion detected (disarmed) - ignored");
            break;
        case EV_ALARM_START:
            Serial.println("ALARM! Motion detected while armed");
            break;
        case EV_ALARM_STOP:
            Serial.println("Alarm stopped - System DISARMED");
            break;
        default:
            Serial.println("Unknown event");
            break;
        }
    }
}

void setup()
{
    Serial.begin(115200);

    pinMode(pirPin, INPUT);
    pinMode(button, INPUT_PULLDOWN);
    pinMode(LED, OUTPUT);
    pinMode(buzzer, OUTPUT);

    motionSem = xSemaphoreCreateBinary();
    dataMutex = xSemaphoreCreateMutex();
    eventQueue = xQueueCreate(10, sizeof(int));

    if (motionSem == NULL || dataMutex == NULL || eventQueue == NULL)
    {
        Serial.println("Object creation failed");
    }
    else
    {
        xTaskCreate(vmotionTask, "Motion", 2048, NULL, 2, NULL);
        xTaskCreate(vbuttonTask, "Button", 2048, NULL, 3, NULL);
        xTaskCreate(valarmTask, "Alarm", 2048, NULL, 2, NULL);
        xTaskCreate(vloggerTask, "Logger", 2048, NULL, 1, NULL);
    }
}

void loop()
{
}
