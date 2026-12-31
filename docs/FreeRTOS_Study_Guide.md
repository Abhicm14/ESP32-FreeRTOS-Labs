# FreeRTOS: 10 Concepts — Study Guide

> **Archived Earlier Edition (1–10 Concept Order):** This Markdown guide uses the older 1–10 numbering and was regenerated from `TickZero-FreeRTOS-Single-File.html` (not included in this repository). For the current **Parts 0–7** roadmap matching the lab folders, see [`resources/FreeRTOS_10_Concepts_Study_Guide.pdf`](../resources/FreeRTOS_10_Concepts_Study_Guide.pdf).

## How to use this document

- Read in order: Concept 1 → 10. Jump to any topic when revising.
- Every concept reads the same way: **Revision → Basic → Intermediate → Advanced**.
- Every level follows the same format: **Blocks (generalized code lines inside each block) → Small Example → Reference Example (Intermediate/Advanced) → API Map → Hands-On**, ending with **Check Yourself**.
- Short, point-wise bullets. Small sentences.
- Names like `name`, `item`, `taskname` are placeholders inside Blocks — while coding, you choose your own names/values. Concrete names appear only inside complete example programs.
- Golden rule for types: copy the type from the API signature. Never guess. (All datatypes and return constants: Appendix A in Reference.)
- Platform: ESP32 DevKit (Arduino) — adjust only pin defines if needed.
- Honest status: updated code examples matching `PDF_AUDIT.md` were compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **No physical hardware test is claimed.**

## Topics

1. Single-Core Reality
2. Non-Blocking Timing
3. Scheduler Automates the Superloop
4. Task = Infinite Loop + Private Stack
5. Context Switch
6. Priorities & Preemption
7. Queues
8. Semaphores
9. Mutexes
10. Tick

---

## Concept 1 — Single-Core Reality

### Revision

- One core runs one instruction stream at a time.
- Code takes turns. Your code decides every turn.
- A long wait blocks everything.

### Basic — Blocks Explanation

Block 1 — Superloop shape

```cpp
for (;;)
{
  doWorkA();
  doWorkB();
}
```

- This loop is the whole program.
- No kernel help. No automatic switching.
- Work A blocks work B. Work B blocks work A.

Block 2 — The timeline

- CPU time is one line.
- At any moment, exactly one block of code owns it.
- Every later concept protects this one line.

### Basic — Small Example

```cpp
// Timeline sketch only. Not a compilable program.
loop: read sensor -> check temp -> blink LED -> repeat
```

- Status: sketch. Shows order only.

### Basic — API Map

| API        | Use                              | Level      |
| ---------- | -------------------------------- | ---------- |
| — (no API) | One instruction stream at a time | Basic idea |

### Basic — Hands-On Practice

- Do: draw the run timeline. A works 3 s. B works 1 s.
- Check: B starts only after A finishes.

### Intermediate — Blocks Explanation

Block 1 — The blocker

- wait(3000); inside A stops B for 3 seconds.
- One long wait freezes all code.

Block 2 — Kernel switch idea

- A blocks on a delay. The kernel runs B instead.
- Switch = save A. Restore B. (Detail: Concept 5.)
- Real coding: Concepts 2 and 3.

### Intermediate — Small Example

```cpp
// Idea only. Real APIs in Concepts 2-3.
Task A: work -> block on delay -> work
Task B: runs while A is blocked
```

- Status: idea sketch.

### Intermediate — API Map

| API      | Use                        | Level                                    |
| -------- | -------------------------- | ---------------------------------------- |
| — (idea) | Blocked task frees the CPU | Intermediate idea, coded in Concepts 2-3 |

### Intermediate — Reference Example

Scenario: superloop with two jobs. Slow work in job A blocks job B.

```cpp
// Superloop reference. Two jobs, one loop. No FreeRTOS here: that is the point.
void waitBusy(long n)
{
   for (volatile long i = 0; i < n; i++)
   {

   }
}
    // busy-wait: CPU stuck in this loop
    float readTempSim() { return 24.5f; }   // pretend sensor job
    void showTemp(float t) { Serial.print(t); }   // pretend display job

void setup()
{
    Serial.begin(115200);
}

void loop()
{
  float t = readTempSim();
  waitBusy(600000);   // slow work: display job cannot run during this wait
  showTemp(t);
}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Watch: B always waits for A.

### Intermediate — Hands-On Practice

- Do: list every long wait in your old superloop code.
- Check: each long wait is a blocker for all other work.

### Advanced — Blocks Explanation

Block 1 — Core ID line

- xPortGetCoreID() returns 0 or 1.
- Use: proof of which core runs your code.

Block 2 — Two cores

- ESP32 has 2 cores.
- Two tasks can truly run at the same time. One per core.
- Single-core rules still apply inside each core.

### Advanced — Small Example

```cpp
// Skeleton line. Fill your own names.
int core = xPortGetCoreID();  // FreeRTOS: which ESP32 core runs this code (0 or 1)
```

- Status: skeleton. Not a full program.

### Advanced — API Map

| API                | Use                       | Level    |
| ------------------ | ------------------------- | -------- |
| `xPortGetCoreID()` | Core number of the caller | Advanced |

### Advanced — Reference Example

Scenario: two tasks print which core runs them.

```cpp
void vPrintTask(void *pvParameter)
{
  const char *name = (const char *)pvParameter;  // FreeRTOS: task parameter received (name text sent at creation)
  for (;;)
  {
    Serial.print(name);
    Serial.print(" runs on core ");
    Serial.println(xPortGetCoreID());  // FreeRTOS: core number running this code (0 or 1)
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms so the other task gets its turn
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreatePinnedToCore(vPrintTask, "TEMP", 2048, (void *)"TEMP", 1, NULL, 0);  // FreeRTOS: pin to core 0
  xTaskCreatePinnedToCore(vPrintTask, "LOG", 2048, (void *)"LOG", 1, NULL, 1);    // FreeRTOS: pin to core 1
}

void loop()
{

}

```

- Status: not compiled here — run on ESP32 (Arduino IDE). Both print every second.

### Advanced — Hands-On Practice

- Do: print the core ID inside two tasks.
- Check: tasks pinned to different cores print different numbers.

### Check Yourself

- One core = one stream. Always? Yes — per core. ESP32 has two cores.

---

## Concept 2 — Non-Blocking Timing

### Revision

- Busy-wait wastes CPU. The CPU spins and does nothing.
- A task should block on time. Then the CPU is free.
- All FreeRTOS times are in ticks. 1 tick = 1 ms by default.

### Basic — Blocks Explanation

Block 1 — Convert line

- pdMS_TO_TICKS(ms) turns milliseconds into ticks.
- Return type: TickType_t.
- Example slot: pdMS_TO_TICKS(500) gives 500 ticks at 1000 Hz.

Block 2 — Delay line

- vTaskDelay(pdMS_TO_TICKS(ms));
- One argument: how long to block.
- No return value.
- The task sleeps. Other tasks use the CPU.

### Basic — Small Example

```cpp
void vBlinkTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  pinMode(4, OUTPUT);
  for (;;)
  {
    digitalWrite(4, HIGH);
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
    digitalWrite(4, LOW);
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}
```

- Status: host syntax-checked only. Compile in Arduino IDE.
- Check: LED 1 s ON, 1 s OFF.

### Basic — API Map

| API                 | Use                            | Level |
| ------------------- | ------------------------------ | ----- |
| `pdMS_TO_TICKS(ms)` | ms → ticks                     | Basic |
| `vTaskDelay(ticks)` | Block this task for a duration | Basic |

### Basic — Hands-On Practice

- Do: blink one LED by task delay. No busy-wait loop.
- Check: 1 s ON / 1 s OFF. CPU free during delays.

### Intermediate — Blocks Explanation

Block 1 — Exact period line

- vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(period));
- Argument 1: address of your TickType_t variable. It gets updated.
- Argument 2: period in ticks.
- Wake time stays exact. No drift.

Block 2 — Clock line

- lastWake = xTaskGetTickCount();
- No arguments.
- Returns TickType_t: ticks since boot.

### Intermediate — Small Example

```cpp
// Skeleton loop. Add your own work function.
TickType_t lastWake = xTaskGetTickCount();  // FreeRTOS: read kernel tick count (ticks since boot)
for (;;)
{
  doWork();  // takes about 3 ms
  vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(10));  // FreeRTOS: block on exact schedule. No drift. &lastWake is updated by the kernel
}
```

- Status: skeleton. Starts every 10 ms exactly.

### Intermediate — API Map

| API                              | Use                       | Level        |
| -------------------------------- | ------------------------- | ------------ |
| `vTaskDelayUntil(&tick, period)` | Exact periodic wake       | Intermediate |
| `xTaskGetTickCount()`            | Read kernel time in ticks | Intermediate |

### Intermediate — Reference Example

Scenario: temperature sampler. Exact 100 ms period. No drift.

```cpp
float readTempSim()
{
    return 20.0f + (xTaskGetTickCount() / 100) % 10;
}  // FreeRTOS: tick count makes a changing fake value

void vSamplerTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  TickType_t lastWake = xTaskGetTickCount();  // FreeRTOS: schedule starts from current tick count
  for (;;)
  {
    Serial.print("sample ");
    Serial.println(readTempSim());
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100));  // FreeRTOS: wake every 100 ms exactly on schedule. No drift
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vSamplerTask, "SAMPLE", 2048, NULL, 1, NULL);  // FreeRTOS: create sampler task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Swap readTempSim() with your sensor library call.

### Intermediate — Hands-On Practice

- Do: loop with 3 ms work + vTaskDelayUntil period 10 ms.
- Check: starts at 10, 20, 30 ms. No drift.
- Bug hunt: work 3 ms + vTaskDelay(10 ms) gives a 13 ms period. Why?

### Advanced — Blocks Explanation

Block 1 — Reverse convert line

- pdTICKS_TO_MS(ticks) turns ticks back into ms.
- Use: readable logging of tick values.

Block 2 — Tick rate setting

- configTICK_RATE_HZ sets ticks per second.
- Default here: 1000. So 1 tick = 1 ms.
- Change the rate. Every tick count changes meaning.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
uint32_t msValue = pdTICKS_TO_MS(xTaskGetTickCount());  // FreeRTOS: read tick count and convert ticks back to milliseconds
```

- Status: skeleton lines.

### Advanced — API Map

| API                    | Use                    | Level    |
| ---------------------- | ---------------------- | -------- |
| `pdTICKS_TO_MS(ticks)` | ticks → ms             | Advanced |
| `configTICK_RATE_HZ`   | Tick frequency setting | Advanced |

### Advanced — Reference Example

Scenario: uptime logger. Prints milliseconds since boot.

```cpp
void vUptimeTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    uint32_t upMs = pdTICKS_TO_MS(xTaskGetTickCount());  // FreeRTOS: read tick count, convert ticks to milliseconds
    Serial.print("uptime ms: ");
    Serial.println(upMs);
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: block 2000 ms between prints
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vUptimeTask, "UPTIME", 2048, NULL, 1, NULL);  // FreeRTOS: create uptime logger task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Prints grow by about 2000 each line.

### Advanced — Hands-On Practice

- Do: print elapsed ms from tick count every second.
- Check: printed ms matches real time at 1000 Hz.

### Check Yourself

- Delay vs delay-until? Delay waits from now. Delay-until waits from the schedule. No drift.

---

## Concept 3 — Scheduler Automates the Superloop

### Revision

- Superloop timing is manual. Errors are silent.
- Scheduler = kernel code. It picks the next ready task.
- You block tasks. The kernel fills the gaps.

### Basic — Blocks Explanation

Block 1 — Start line

- vTaskStartScheduler();
- No arguments. No return.
- Native FreeRTOS: you call this once.
- Arduino-ESP32: the framework calls it for you. Never call it there.

Block 2 — Ready or blocked

- Ready task: waiting for CPU.
- Blocked task: waiting for time or an event.
- Running task: using the CPU right now.
- Scheduler runs ready tasks. Blocked tasks cost nothing.

### Basic — Small Example

```cpp
// Shape only. Full programs in Concept 4.
create tasks -> start scheduler -> kernel runs tasks forever
```

- Status: shape sketch.

### Basic — API Map

| API                     | Use                            | Level |
| ----------------------- | ------------------------------ | ----- |
| `vTaskStartScheduler()` | Start scheduling (native only) | Basic |

### Basic — Hands-On Practice

- Do: run two delay-blink tasks on two LEDs.
- Check: both blink. Neither blocks the other.

### Intermediate — Blocks Explanation

Block 1 — Yield line

- taskYIELD();
- No arguments. No return.
- Use: offer CPU to an equal-priority ready task. Once.

Block 2 — Control lines

- vTaskDelete(taskname); — ends a task. Frees its stack.
- vTaskSuspend(taskname); — stops a task. It cannot run.
- vTaskResume(taskname); — wakes a suspended task.
- Argument: the task handle. By value. No &.

### Intermediate — Small Example

```cpp
// Skeleton lines. Fill your own names.
vTaskSuspend(taskname);  // FreeRTOS: pause this task so it cannot run
vTaskResume(taskname);  // FreeRTOS: resume the paused task
taskYIELD();  // FreeRTOS: offer the CPU to an equal/higher ready task, right now
```

- Status: skeleton lines.

### Intermediate — API Map

| API                    | Use                                   | Level        |
| ---------------------- | ------------------------------------- | ------------ |
| `taskYIELD()`          | Voluntary switch to equal/higher task | Intermediate |
| `vTaskDelete(handle)`  | End a task                            | Intermediate |
| `vTaskSuspend(handle)` | Pause a task                          | Intermediate |
| `vTaskResume(handle)`  | Resume a paused task                  | Intermediate |

### Intermediate — Reference Example

Scenario: pause data logging during calibration. Resume after.

```cpp
TaskHandle_t logHandle;  // FreeRTOS type: ID card of the logger task, stored for suspend/resume

void vLogTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    Serial.println("logging...");
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: block 500 ms between log lines
  }
}

void vControlTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    vTaskDelay(pdMS_TO_TICKS(3000));  // FreeRTOS: block 3000 ms. Logger runs during this time
    vTaskSuspend(logHandle);  // FreeRTOS: pause the logger task now
    Serial.println("logging paused");
    vTaskDelay(pdMS_TO_TICKS(3000));  // FreeRTOS: block 3000 ms. Logger stays paused
    vTaskResume(logHandle);  // FreeRTOS: resume the logger task
    Serial.println("logging resumed");
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vLogTask, "LOG", 2048, NULL, 1, &logHandle);  // FreeRTOS: create logger. Handle saved into logHandle
  xTaskCreate(vControlTask, "CONTROL", 2048, NULL, 1, NULL);  // FreeRTOS: create control task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Log lines stop for 3 s, then return.

### Intermediate — Hands-On Practice

- Do: task B suspends task A for 5 s, then resumes it.
- Check: A stops. A restarts. No crash.

### Advanced — Blocks Explanation

Block 1 — State line

- eTaskGetState(taskname) returns the task state.
- States: Ready, Blocked, Suspended, Running, Deleted.
- Use: debug prints. Proof of scheduler behaviour.

Block 2 — Idle task

- Kernel always has an idle task.
- Idle runs when nothing else is ready.
- Idle cleans up deleted tasks.
- Rule: never starve idle. Always block somewhere.

### Advanced — Small Example

```cpp
// Skeleton line. Fill your own name.
eTaskState state = eTaskGetState(taskname);  // FreeRTOS: read task state (Ready/Blocked/Running) for debug
```

- Status: skeleton line.

### Advanced — API Map

| API                     | Use                       | Level    |
| ----------------------- | ------------------------- | -------- |
| `eTaskGetState(handle)` | Read task state for debug | Advanced |

### Advanced — Reference Example

Scenario: watch task prints the sensor task state. Proof of scheduling.

```cpp
TaskHandle_t sensorHandle;  // FreeRTOS type: ID card of the sensor task, stored for state checks

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    Serial.println("sensor: reading done");
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: block 2000 ms between readings
  }
}

void vWatchTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    eTaskState st = eTaskGetState(sensorHandle);  // FreeRTOS: read sensor task state now (Ready/Blocked/Running)
    Serial.print("sensor state code: ");
    Serial.println((int)st);
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: block 500 ms between checks
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vSensorTask, "SENSOR", 2048, NULL, 1, &sensorHandle);  // FreeRTOS: create sensor. Handle saved into sensorHandle
  xTaskCreate(vWatchTask, "WATCH", 2048, NULL, 1, NULL);  // FreeRTOS: create watch task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Blocked code shows while sensor delays.

### Advanced — Hands-On Practice

- Do: print a task state before and during its delay.
- Check: Ready/Running outside delay. Blocked inside delay.

### Check Yourself

- Who picks the next task? The scheduler. Blocked tasks are skipped.

---

## Concept 4 — Task = Infinite Loop + Private Stack

### Revision

- A task is a function that never returns.
- Each task has its own stack. Private memory.
- Tasks are created by the kernel.

### Basic — Blocks Explanation

Block 1 — Function signature

```cpp
void taskFunction(void *pvParameter)
{
  for (;;)
  {
    /* your work */
  }
}
```

- Return type: void. Tasks never return.
- Argument: void \*pvParameter. One generic box.
- First line in your code: (void)pvParameter; if unused.

Block 2 — Create line

- xTaskCreate(taskFunction, "name", stackSize, parameterValue, priority, handleArg);
- Arg 1: function name. Exact spelling.
- Arg 2: task name text.
- Arg 3: stack size. ESP32 Arduino: bytes.
- Arg 4: parameter value. Sent as void \*.
- Arg 5: priority. Higher number = runs first.
- Arg 6: handle address, or NULL.
- Return: BaseType_t. pdPASS = created. pdFAIL = failed.

### Basic — Small Example

```cpp
void vLedTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  pinMode(2, OUTPUT);

  for (;;)
  {
    digitalWrite(2, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
    digitalWrite(2, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}

void setup()
{
  BaseType_t ok = xTaskCreate(vLedTask, "LED", 2048, NULL, 1, NULL);  // FreeRTOS: stack in bytes (not words). Check pdPASS
  if (ok != pdPASS) { /* create failed: stop and blink error */ }
}

void loop()
{

}
```

- Status: host syntax-checked only.
- Check: LED blinks. loop() stays empty.

### Basic — API Map

| API                 | Use                 | Level |
| ------------------- | ------------------- | ----- |
| `xTaskCreate(...)`  | Create a task       | Basic |
| `pdPASS` / `pdFAIL` | Create result check | Basic |

### Basic — Hands-On Practice

- Do: one blink task. Check the create return value.
- Check: pdPASS on success.
- Bug hunt: function name in create call differs by one letter. What happens?

### Intermediate — Blocks Explanation

Block 1 — Handle line

- TaskHandle_t taskname;
- This line is optional.
- Write it only if you control the task later.
- Pass &taskname as arg 6. Otherwise pass NULL.

Block 2 — Parameter way 1: integer box

- Send: (void \*)pinNumber;
- Receive: int pin = (int)pvParameter;
- Use: one function. Many LEDs. This is your Lesson 2 pattern.

Block 3 — Parameter way 2: address

- Send: &myVariable;
- Receive: cast the pointer to your real type.
- Use: the task reads or writes your variable.

### Intermediate — Small Example

```cpp
// Skeleton. One function, two LEDs.
void vLedTask(void *pvParameter)
{
  int pin = (int)pvParameter;  // FreeRTOS: receive the value passed at task creation
  pinMode(pin, OUTPUT);
  for (;;)
  {
    /* blink this pin */
  }
}
// setup: xTaskCreate(vLedTask, "L1", 1024, (void *)2, 1, NULL); // bytes; use 2048 if adding Serial
// setup: xTaskCreate(vLedTask, "L2", 1024, (void *)4, 1, NULL); // bytes; use 2048 if adding Serial
```

- Status: skeleton with real call pattern.

### Intermediate — API Map

| API                      | Use                          | Level        |
| ------------------------ | ---------------------------- | ------------ |
| `TaskHandle_t taskname;` | Task ID card. Only if needed | Intermediate |

### Intermediate — Reference Example

Scenario: one counter function for two buttons. Pin passed as parameter.

```cpp
void vCountTask(void *pvParameter)
{
  int pin = (int)pvParameter;  // FreeRTOS: receive pin number passed at creation
  pinMode(pin, INPUT_PULLDOWN);
  int last = LOW;
  int count = 0;
  for (;;)
  {
    int now = digitalRead(pin);
    if (now == HIGH && last == LOW)
    {
      count++;
      Serial.print("pin ");
      Serial.print(pin);
      Serial.print(" presses: ");
      Serial.println(count);
    }
    last = now;
    vTaskDelay(pdMS_TO_TICKS(50));  // FreeRTOS: block 50 ms between checks
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vCountTask, "BTN1", 2048, (void *)16, 1, NULL);  // FreeRTOS: create counter. Parameter = pin 16 as box value
  xTaskCreate(vCountTask, "BTN2", 2048, (void *)17, 1, NULL);  // FreeRTOS: create counter. Parameter = pin 17 as box value
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Wire buttons to GPIO 16 and 17 with pulldown.

### Intermediate — Hands-On Practice

- Do: one function for 2 LEDs. Pin by parameter.
- Check: both LEDs blink from the same function.

### Advanced — Blocks Explanation

Block 1 — Pinned create line

- xTaskCreatePinnedToCore(taskFunction, "name", stackBytes, param, priority, handleArg, core);
- Extra last arg: core 0 or 1.
- Use: force a task onto one ESP32 core.

Block 2 — Stack margin line

- uxTaskGetStackHighWaterMark(NULL) returns free stack bytes on ESP32 Arduino (`StackType_t` is `uint8_t`; upstream FreeRTOS ports return words).
- Use: prove your stack size is safe.
- Rule: keep a healthy margin. Small margin = bigger stack.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
xTaskCreatePinnedToCore(taskFunction, "name", 3072, NULL, 1, NULL, 1);  // FreeRTOS: create task pinned to one core (last argument = core 0 or 1)
UBaseType_t freeBytes = uxTaskGetStackHighWaterMark(NULL);  // FreeRTOS: free stack bytes left; keep a safe margin
```

- Status: skeleton lines.

### Advanced — API Map

| API                                   | Use                         | Level    |
| ------------------------------------- | --------------------------- | -------- |
| `xTaskCreatePinnedToCore(...)`        | Create task on a fixed core | Advanced |
| `uxTaskGetStackHighWaterMark(handle)` | Free stack margin in bytes  | Advanced |

### Advanced — Reference Example

Scenario: sampler pinned to core 1. Prints free stack margin.

```cpp
void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  TickType_t lastWake = xTaskGetTickCount();  // FreeRTOS: schedule starts from current tick count
  for (;;)
  {
    Serial.print("sample on core ");
    Serial.print(xPortGetCoreID());  // FreeRTOS: core running this task (expect 1: pinned)
    Serial.print(", free stack bytes: ");
    Serial.println(uxTaskGetStackHighWaterMark(NULL));  // FreeRTOS: stack margin left. Small number = stack too small
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(2000));  // FreeRTOS: wake every 2000 ms exactly on schedule
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreatePinnedToCore(vSensorTask, "SENSOR", 3072, NULL, 2, NULL, 1);  // FreeRTOS: create task pinned to core 1, stack 3072 bytes
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Core prints 1 every time.

### Advanced — Hands-On Practice

- Do: pin a blink task to core 1. Print its core ID.
- Check: ID prints 1. Stack margin stays comfortably above zero.

### Check Yourself

- 6 create arguments. From memory? Function, name, stack, parameter, priority, handle.

---

## Concept 5 — Context Switch

### Revision

- Switch = stop task A. Start task B.
- A resumes later. Exactly where it stopped.
- Your code never sees the switch. The kernel does it.

### Basic — Blocks Explanation

Block 1 — Save step

- Kernel saves A's registers.
- Kernel saves A's stack pointer.
- A's whole state sits on A's own stack.

Block 2 — Restore step

- Kernel loads B's stack pointer.
- Kernel restores B's registers.
- B continues from its saved point.

### Basic — Small Example

```cpp
// Steps only. Kernel code. Not your code.
1. A blocks on delay.
2. Kernel saves A (registers + stack pointer).
3. Kernel restores B.
4. B runs.
5. B blocks. Kernel restores A. A continues.
```

- Status: step list. Not compilable. Nothing to write.

### Basic — API Map

| API             | Use                          | Level      |
| --------------- | ---------------------------- | ---------- |
| — (kernel work) | Save + restore between tasks | Basic idea |

### Basic — Hands-On Practice

- Do: two tasks print counters. One delays 100 ms. One delays 300 ms.
- Check: pin both tasks to Core 1 so they share one CPU core. Counters interleave without resetting; print order on shared ticks (0/300 ms) is not guaranteed.

### Intermediate — Blocks Explanation

Block 1 — Switch triggers

- Task blocks: delay, queue wait, semaphore wait.
- Task finishes its work and yields.
- Tick interrupt: higher-priority task became ready.

Block 2 — How it happens

- Cortex-M: PendSV interrupt does the switch.
- ESP32 port: switch inside the tick interrupt path.
- Point for you: switches happen at block points. Mostly.

### Intermediate — Small Example

```cpp
// Skeleton lines. Fill your own names.
vTaskDelay(pdMS_TO_TICKS(100));   // block point: switch can happen
xQueueReceive(q, &item, portMAX_DELAY);  // block point: switch can happen
```

- Status: skeleton lines. Mark your block points.

### Intermediate — API Map

| API                 | Use                           | Level             |
| ------------------- | ----------------------------- | ----------------- |
| — (kernel triggers) | Blocking calls cause switches | Intermediate idea |

### Intermediate — Reference Example

Scenario: sensor sends temperatures. Display task receives and prints. Switches happen at block points.

```cpp
QueueHandle_t q;  // FreeRTOS type: queue ID card shared by both tasks

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 24.0f;

  for (;;)
  {
    xQueueSend(q, &t, portMAX_DELAY);  // FreeRTOS: send temperature. Blocks here if queue full (switch point)
    t = t + 0.5f;
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms (switch point)
  }
}

void vDisplayTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 0;

  for (;;)
  {
    if (xQueueReceive(q, &t, portMAX_DELAY) == pdTRUE) {  // FreeRTOS: receive temperature. Sleeps here until data (switch point)
      Serial.print("display: ");
      Serial.println(t);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  q = xQueueCreate(5, sizeof(float));  // FreeRTOS: create queue (5 floats); NULL = failed
  xTaskCreatePinnedToCore(vSensorTask, "SENSOR", 2048, NULL, 1, NULL, 1);   // FreeRTOS: prio 1, core 1
  xTaskCreatePinnedToCore(vDisplayTask, "DISPLAY", 2048, NULL, 2, NULL, 1); // FreeRTOS: prio 2 > 1, core 1
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Display prints new values as they arrive.

### Intermediate — Hands-On Practice

- Do: mark every block point in your queue LED program.
- Check: each block point can switch tasks. No other line needs to.

### Advanced — Blocks Explanation

Block 1 — Yield line

- taskYIELD();
- Offer CPU now. No waiting.
- Ready equal/higher task runs next.

Block 2 — ISR yield line

- portYIELD_FROM_ISR(woken);
- Call at the end of an ISR. Only if a task woke.
- woken = BaseType_t flag from the ISR give/send call.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
taskYIELD();  // FreeRTOS: offer the CPU to an equal/higher ready task, right now
// inside ISR, after a give that woke a task:
portYIELD_FROM_ISR(woken);  // FreeRTOS: switch tasks now if the ISR woke one up
```

- Status: skeleton lines.

### Advanced — API Map

| API                         | Use                         | Level    |
| --------------------------- | --------------------------- | -------- |
| `taskYIELD()`               | Voluntary switch, right now | Advanced |
| `portYIELD_FROM_ISR(woken)` | Switch right after an ISR   | Advanced |

### Advanced — Reference Example

Scenario: button interrupt signals. Task prints. Switch right after the interrupt.

```cpp
SemaphoreHandle_t btnSem;  // FreeRTOS type: semaphore ID card (button signal)

void IRAM_ATTR vButtonIsr()
{
  BaseType_t woke = pdFALSE;  // FreeRTOS type: flag. The ISR give call writes it
  xSemaphoreGiveFromISR(btnSem, &woke);  // FreeRTOS ISR: give signal from interrupt. woke = a task woke up
  portYIELD_FROM_ISR(woke);  // FreeRTOS: switch to the woken task right after the ISR, if needed
}

void vPressTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    if (xSemaphoreTake(btnSem, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: sleep until button signal. pdTRUE = signal came
      Serial.println("button pressed");
    }
  }
}

void setup()
{
  Serial.begin(115200);
  btnSem = xSemaphoreCreateBinary();  // FreeRTOS: create binary semaphore; NULL = failed
  pinMode(16, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(16), vButtonIsr, RISING);  // Arduino: debounce real buttons in HW/SW
  xTaskCreate(vPressTask, "PRESS", 2048, NULL, 1, NULL);  // FreeRTOS: create task waiting for the signal
}

void loop()
{

}
```

- Status: reference skeleton. Not compiled here. Full interrupt coding comes step by step later.

### Advanced — Hands-On Practice

- Do: two equal-priority tasks pinned to Core 1. One calls taskYIELD() in its loop.
- Check: both tasks get CPU turns. Neither starves.

### Check Yourself

- What is saved? What is restored? Registers + stack pointer. On the task's own stack.

---

## Concept 6 — Priorities & Preemption

### Revision

- Priority = importance number.
- Higher number wins the CPU. ESP32 FreeRTOS: higher = more important.
- A running low task is preempted by a ready high task.

### Basic — Blocks Explanation

Block 1 — Priority argument

- Priority sits in xTaskCreate arg 5.
- Small project numbers: 1, 2, 3.
- 0 is idle. User tasks start at 1.

Block 2 — Preemption idea

- High task becomes ready. Low task stops mid-line.
- Low task resumes later. No work lost.
- Equal priority: both can run. On ESP32 Arduino, time slicing (`configUSE_TIME_SLICING == 1`) alternates ready equal-priority tasks on tick interrupts, plus block/yield points.

### Basic — Small Example

```cpp
// Skeleton create calls. Fill your own names.
xTaskCreatePinnedToCore(vSensorTask, "SENSOR", 2048, NULL, 2, NULL, 1); // prio 2, core 1, bytes
xTaskCreatePinnedToCore(vLedTask,    "LED",    2048, NULL, 1, NULL, 1); // prio 1, core 1, bytes
```

- Status: skeleton lines.

### Basic — API Map

| API                     | Use                        | Level |
| ----------------------- | -------------------------- | ----- |
| priority (create arg 5) | Fixed priority at creation | Basic |

### Basic — Hands-On Practice

- Do: sensor task priority 2. LED task priority 1.
- Check: sensor work never waits for LED work.

### Intermediate — Blocks Explanation

Block 1 — Set line

- vTaskPrioritySet(taskname, newPriority);
- Arg 1: handle, by value. No &.
- Arg 2: new priority number.
- No return value.

Block 2 — Get lines

- uxTaskPriorityGet(taskname) returns UBaseType_t.
- xTaskGetCurrentTaskHandle() returns your own handle.
- Use: read first. Then decide. Then set.

### Intermediate — Small Example

```cpp
// Skeleton lines. Fill your own names.
TaskHandle_t self = xTaskGetCurrentTaskHandle();  // FreeRTOS: get this task's own handle
UBaseType_t now = uxTaskPriorityGet(self);  // FreeRTOS: read a task's priority
vTaskPrioritySet(self, now + 1);  // FreeRTOS: set task priority (handle by value, no &)
```

- Status: skeleton lines.

### Intermediate — API Map

| API                              | Use                        | Level        |
| -------------------------------- | -------------------------- | ------------ |
| `vTaskPrioritySet(handle, prio)` | Change priority at runtime | Intermediate |
| `uxTaskPriorityGet(handle)`      | Read current priority      | Intermediate |
| `xTaskGetCurrentTaskHandle()`    | Your own handle            | Intermediate |

### Intermediate — Reference Example

Scenario: controller raises its own priority when temperature is high.

```cpp
QueueHandle_t q;  // FreeRTOS type: queue ID card (temperatures arrive here)

void vSimTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float seq[5] = {24.0f, 26.0f, 31.0f, 33.0f, 25.0f};
  int i = 0;
  for (;;)
  {
    xQueueSend(q, &seq[i], portMAX_DELAY);  // FreeRTOS: send simulated temperature. Blocks if queue full
    i = (i + 1) % 5;
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms between values
  }
}

void vControlTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  TaskHandle_t self = xTaskGetCurrentTaskHandle();  // FreeRTOS: get this task's own handle
  float t = 0;
  for (;;)
  {
    if (xQueueReceive(q, &t, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: receive temperature. Sleeps until data
      UBaseType_t prio = uxTaskPriorityGet(self);  // FreeRTOS: read own priority now
      if (t >= 30.0f && prio < 3)
      {
        vTaskPrioritySet(self, 3);  // FreeRTOS: raise own priority to 3 (handle by value)
        Serial.println("hot: priority raised to 3");
      }
      else if (t < 30.0f && prio > 1)
      {
        vTaskPrioritySet(self, 1);  // FreeRTOS: set own priority back to 1 (handle by value)
        Serial.println("cool: priority back to 1");
      }
    }
  }
}

void setup()
{
  Serial.begin(115200);
  q = xQueueCreate(5, sizeof(float));  // FreeRTOS: create queue (5 floats); NULL = failed
  xTaskCreatePinnedToCore(vSimTask, "SIM", 2048, NULL, 1, NULL, 1);         // FreeRTOS: prio 1, core 1
  xTaskCreatePinnedToCore(vControlTask, "CONTROL", 2048, NULL, 1, NULL, 1); // FreeRTOS: prio 1, core 1
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Swap vSimTask with your real sensor task later.

### Intermediate — Hands-On Practice

- Do: print own priority. Raise it by 1. Print again.
- Check: second print is one higher.

### Advanced — Blocks Explanation

Block 1 — Limit setting

- configMAX_PRIORITIES = number of priority levels.
- Priorities run 0 to one less than this value.

Block 2 — Inheritance pointer

- Mutex gives temporary priority boost. Holder runs faster.
- This stops priority inversion.
- Full detail: Concept 9.

Block 3 — Starvation warning

- High task always blocks. Or low tasks never run.
- Every task must block somewhere. No exceptions.

### Advanced — Small Example

```cpp
// Skeleton line. Fill your own names.
vTaskPrioritySet(taskname, configMAX_PRIORITIES - 1);  // FreeRTOS: set task priority (handle by value, no &)
```

- Status: skeleton line.

### Advanced — API Map

| API                    | Use                       | Level    |
| ---------------------- | ------------------------- | -------- |
| `configMAX_PRIORITIES` | Number of priority levels | Advanced |

### Advanced — Reference Example

Scenario: urgent task at priority 3 vs heartbeat at priority 1 (Core 1). Heartbeat still runs, because urgent blocks.

```cpp
void vUrgentTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    Serial.println("urgent check");
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms. This block lets the low task run
  }
}

void vHeartbeatTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    Serial.println("alive");
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: block 2000 ms between heartbeats
  }
}

void setup()
{
  Serial.begin(115200);
  Serial.print("priority levels: ");
  Serial.println(configMAX_PRIORITIES);  // FreeRTOS setting: number of priority levels available
  xTaskCreatePinnedToCore(vUrgentTask, "URGENT", 2048, NULL, 3, NULL, 1);   // core 1; avoid max prio 24 / core 0
  xTaskCreatePinnedToCore(vHeartbeatTask, "HEART", 2048, NULL, 1, NULL, 1); // core 1, 2048 bytes for Serial
}

void loop()
{

}
```

- Status: compiled with Arduino-ESP32 3.3.12 (no hardware test). Pinned to Core 1 so removing URGENT's delay actually freezes HEART. Avoid hogging Core 0 or priority 24 (`configMAX_PRIORITIES == 25`) or the watchdog may reset.

### Advanced — Hands-On Practice

- Do: set URGENT to priority 3 and HEART to 1, both on Core 1, then remove URGENT's delay.
- Check: HEART stops printing while URGENT never blocks. Add a delay back and both run again.

### Check Yourself

- Higher number = ? Higher importance. It preempts. It runs first.

---

## Concept 7 — Queues

### Revision

- Queue = mailbox. Fixed length. FIFO order.
- Send copies data in. Receive copies data out.
- Tasks communicate without shared variables.

### Basic — Blocks Explanation

Block 1 — Variable

- QueueHandle_t name;
- ID card for the queue object.
- Declare global. All sender/receiver tasks share it.
- Declaration alone creates nothing.

Block 2 — Create line

- name = xQueueCreate(length, sizeof(itemType));
- Arg 1: max items. Arg 2: bytes per item.
- Returns handle. NULL = creation failed.
- Create before tasks start. Check for NULL.

Block 3 — Send line

- xQueueSend(name, &item, ticksToWait);
- Arg 2 is an address. Kernel copies from it.
- Returns pdPASS (sent) or pdFALSE (full/timeout).
- Item type must match create size exactly.

Block 4 — Receive line

- xQueueReceive(name, &item, ticksToWait) == pdTRUE
- Arg 2 is an address. Kernel copies into it.
- pdTRUE = item copied. pdFALSE = nothing arrived.
- Read your variable only after pdTRUE.

### Basic — Small Example

```cpp
QueueHandle_t q;

void vSendTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  uint8_t cmd = 1;

  for (;;)
  {
    xQueueSend(q, &cmd, 0);  // FreeRTOS: send item. Data is copied into the queue.
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
    cmd = !cmd;
  }
}

void vLedTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  uint8_t cmd = 0;

  for (;;)
  {
    if (xQueueReceive(q, &cmd, 0) == pdTRUE)
    {  // FreeRTOS: receive item. Data is copied into your variable; pdTRUE = got it.
      digitalWrite(2, cmd ? HIGH : LOW);
    }
    vTaskDelay(pdMS_TO_TICKS(200));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}

void setup()
{
    q = xQueueCreate(5, sizeof(uint8_t)); /* create tasks here */
}  // FreeRTOS: create queue (length items, item size in bytes); NULL = failed
```

- Status: host syntax-checked only.

### Basic — API Map

| API                             | Use              | Level |
| ------------------------------- | ---------------- | ----- |
| `xQueueCreate(length, size)`    | Create queue     | Basic |
| `xQueueSend(q, &item, wait)`    | Send one item    | Basic |
| `xQueueReceive(q, &item, wait)` | Receive one item | Basic |

### Basic — Hands-On Practice

- Do: sender sends 1/0 every 1 s. Receiver polls every 200 ms. LED follows.
- Check: LED ON 1 s, OFF 1 s.
- Bug hunt: queue created with sizeof(uint16_t). Items are uint8_t. Find the fault.

### Intermediate — Blocks Explanation

Block 1 — Blocking receive

- xQueueReceive(name, &item, portMAX_DELAY)
- Task sleeps inside the call.
- Kernel wakes it the instant an item arrives.
- Zero polling. Zero wasted CPU.

Block 2 — Timed waits

- Send wait: pdMS_TO_TICKS(ms) waits for space.
- Receive wait: pdMS_TO_TICKS(ms) waits for data.
- Timeout returns pdFALSE. Handle it. Every time.

Block 3 — Peek and count lines

- xQueuePeek(q, &item, wait) copies without removing.
- uxQueueMessagesWaiting(q) returns items inside.
- Use: debug prints. State checks.

### Intermediate — Small Example

```cpp
// Skeleton receiver. Blocking way. No polling delay.
void vLedTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  uint8_t cmd = 0;
  for (;;)
  {
    if (xQueueReceive(q, &cmd, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: receive item. Data is copied into your variable; pdTRUE = got it. portMAX_DELAY = sleep until it happens.
      digitalWrite(2, cmd ? HIGH : LOW);
    }
  }
}
```

- Status: skeleton receiver. Compile with your sender.

### Intermediate — API Map

| API                          | Use                    | Level        |
| ---------------------------- | ---------------------- | ------------ |
| `portMAX_DELAY` (wait arg)   | Block until data/space | Intermediate |
| `xQueuePeek(q, &item, wait)` | Look without removing  | Intermediate |
| `uxQueueMessagesWaiting(q)`  | Items currently inside | Intermediate |

### Intermediate — Reference Example

Scenario: temperature logger. Peek at next value, then remove it. Count debug prints.

```cpp
QueueHandle_t q;  // FreeRTOS type: queue ID card shared by producer and logger

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 20.0f;
  for (;;)
  {
    xQueueSend(q, &t, portMAX_DELAY);  // FreeRTOS: send temperature. Blocks if queue full
    Serial.print("waiting now: ");
    Serial.println(uxQueueMessagesWaiting(q));  // FreeRTOS: items inside the queue right now (debug)
    t = t + 1.0f;
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms between samples
  }
}

void vLogTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float next = 0;
  float t = 0;
  for (;;) {
    xQueuePeek(q, &next, portMAX_DELAY);  // FreeRTOS: copy next item WITHOUT removing. Sleeps until data
    Serial.print("next will be: ");
    Serial.println(next);
    if (xQueueReceive(q, &t, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: receive and remove the item now
      Serial.print("logged: ");
      Serial.println(t);
    }
  }
}

void setup()
{
  Serial.begin(115200);
  q = xQueueCreate(5, sizeof(float));  // FreeRTOS: create queue (5 floats); NULL = failed
  xTaskCreate(vSensorTask, "SENSOR", 2048, NULL, 1, NULL);  // FreeRTOS: create producer task
  xTaskCreate(vLogTask, "LOG", 2048, NULL, 1, NULL);  // FreeRTOS: create logger task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Peek shows the value. Receive removes it.

### Intermediate — Hands-On Practice

- Do: same LED program. Receive with portMAX_DELAY. Delete the 200 ms delay.
- Check: switches are instant. Receiver task uses almost no CPU.
- Compare: poll vs blocking. Write one line on each.

### Advanced — Blocks Explanation

Block 1 — Overwrite line

- xQueueOverwrite(q, &item);
- Queue length must be 1.
- Always keeps only the newest value.
- Use: latest sensor value. Old value does not matter.

Block 2 — Front send line

- xQueueSendToFront(q, &item, wait);
- Item jumps to the front of the line.
- Use: urgent items only. Rarely needed.

Block 3 — Care lines

- xQueueReset(q) empties the queue.
- vQueueDelete(q) frees the queue memory.
- xQueueCreateStatic(...) uses your fixed memory. No heap.

Block 4 — ISR lines

- xQueueSendFromISR(q, &item, &woken);
- xQueueReceiveFromISR(q, &item, &woken);
- &woken: kernel writes back if a task woke up.
- Use these forms only inside interrupt handlers.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
xQueueOverwrite(q1, &latest);  // FreeRTOS: keep only the newest value (queue length must be 1)
xQueueSendToFront(q, &urgent, 0);  // FreeRTOS: send urgent item to the front of the queue
// inside ISR only:
xQueueSendFromISR(q, &item, &woken);  // FreeRTOS ISR: send item from interrupt; &woken = a task woke up
```

- Status: skeleton lines.

### Advanced — API Map

| API                                      | Use                        | Level    |
| ---------------------------------------- | -------------------------- | -------- |
| `xQueueOverwrite(q, &item)`              | Length-1. Keep newest only | Advanced |
| `xQueueSendToFront(q, &item, wait)`      | Urgent item first          | Advanced |
| `xQueueReset(q)`                         | Empty the queue            | Advanced |
| `vQueueDelete(q)`                        | Free queue memory          | Advanced |
| `xQueueCreateStatic(...)`                | Fixed-memory queue         | Advanced |
| `xQueueSendFromISR(q, &item, &woken)`    | Send inside ISR            | Advanced |
| `xQueueReceiveFromISR(q, &item, &woken)` | Receive inside ISR         | Advanced |

### Advanced — Reference Example

Scenario: display always shows the newest temperature. Old values are skipped. Queue uses your fixed memory.

```cpp
QueueHandle_t latestQ;  // FreeRTOS type: queue ID card (length 1, newest only)
static StaticQueue_t queueBuffer;  // FreeRTOS type: queue control memory supplied by you (static create)
static uint8_t itemBuffer[sizeof(float)];  // your storage bytes for the one queued float

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 20.0f;
  for (;;)
  {
    xQueueOverwrite(latestQ, &t);  // FreeRTOS: overwrite. Only the newest value survives
    t = t + 0.5f;
    vTaskDelay(pdMS_TO_TICKS(200));  // FreeRTOS: block 200 ms between samples
  }
}

void vDisplayTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 0;
  for (;;)
  {
    if (xQueueReceive(latestQ, &t, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: receive newest value. Sleeps until data
      Serial.print("display shows: ");
      Serial.println(t);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms. Display refresh is slow on purpose
  }
}

void setup()
{
  Serial.begin(115200);
  latestQ = xQueueCreateStatic(1, sizeof(float), itemBuffer, &queueBuffer);  // FreeRTOS: create queue in YOUR fixed memory (length 1)
  xTaskCreate(vSensorTask, "SENSOR", 2048, NULL, 1, NULL);  // FreeRTOS: create producer task
  xTaskCreate(vDisplayTask, "DISPLAY", 2048, NULL, 1, NULL);  // FreeRTOS: create display task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Display jumps over values. Always newest.

### Advanced — Hands-On Practice

- Do: length-1 queue. Sender overwrites every 200 ms. Receiver prints values.
- Check: receiver only ever sees fresh values. No buildup.

### Check Yourself

- **&item in send vs receive?** Send copies from it. Receive copies into it.
- Poll or block? Poll = your delay loop. Block = kernel wakes you. Block wins for pure waiting.

---

## Concept 8 — Semaphores

### Revision

- Semaphore carries no data. Signal only.
- Think: a bell. Or a token count.
- One task gives. Another task waits.

### Basic — Blocks Explanation

Block 1 — Variable

- SemaphoreHandle_t name;
- ID card for the semaphore object.
- Declare global. Giver and waiter share it.

Block 2 — Create line

- name = xSemaphoreCreateBinary();
- No arguments. Binary = token is 0 or 1.
- Returns handle. NULL = creation failed.
- Starts empty. Token = 0.

Block 3 — Give line

- xSemaphoreGive(name);
- One argument: which semaphore.
- Returns pdTRUE / pdFALSE.
- Effect: token 0 → 1. Blocked waiter wakes instantly.

Block 4 — Take line

- xSemaphoreTake(name, ticksToWait);
- pdTRUE = token taken. pdFALSE = timeout.
- Take with portMAX_DELAY: sleeps until given.
- No & here. Nothing is copied.

### Basic — Small Example

```cpp
SemaphoreHandle_t bell;

void vSignalTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    xSemaphoreGive(bell);  // FreeRTOS: give token / unlock (mutex rule: owner only).
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}

void vLedTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    if (xSemaphoreTake(bell, portMAX_DELAY) == pdTRUE)
    {  // FreeRTOS: take token/lock. pdTRUE = success, pdFALSE = timeout. portMAX_DELAY = sleep until it happens.
      digitalWrite(2, HIGH);
      vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
      digitalWrite(2, LOW);
    }
  }
}

void setup()
{
    bell = xSemaphoreCreateBinary(); /* create tasks here */
}  // FreeRTOS: create binary semaphore (one token: 0 or 1); NULL = failed
```

- Status: host syntax-checked only.

### Basic — API Map

| API                          | Use              | Level |
| ---------------------------- | ---------------- | ----- |
| `xSemaphoreCreateBinary()`   | Create 0/1 token | Basic |
| `xSemaphoreGive(name)`       | Send signal      | Basic |
| `xSemaphoreTake(name, wait)` | Wait for signal  | Basic |

### Basic — Hands-On Practice

- Do: signal task gives every 2 s. LED task blocks on take. LED ON 1 s.
- Check: ON 1 s every 2 s. No polling anywhere.

### Intermediate — Blocks Explanation

Block 1 — Timed take

- xSemaphoreTake(name, pdMS_TO_TICKS(500))
- Waits up to 500 ms. Then returns pdFALSE.
- Use: waiter also has other work. Or a timeout alarm.

Block 2 — Count line

- uxSemaphoreGetCount(name) returns tokens available: 0 or 1 here.
- Use: debug prints. State checks.

Block 3 — Full give

- Giving when token is already 1: no stacking.
- Return is pdFALSE.
- Two quick gives = one signal. Count the events yourself if each matters.

### Intermediate — Small Example

```cpp
// Skeleton lines. Fill your own names.
if (xSemaphoreTake(bell, pdMS_TO_TICKS(500)) == pdTRUE)
{
    /* signal */
}  // FreeRTOS: take token/lock. pdTRUE = success, pdFALSE = timeout.
UBaseType_t tokens = uxSemaphoreGetCount(bell);  // FreeRTOS: how many tokens are available right now
```

- Status: skeleton lines.

### Intermediate — API Map

| API                                       | Use                   | Level        |
| ----------------------------------------- | --------------------- | ------------ |
| `xSemaphoreTake(name, pdMS_TO_TICKS(ms))` | Timed wait for signal | Intermediate |
| `uxSemaphoreGetCount(name)`               | Tokens available now  | Intermediate |

### Intermediate — Reference Example

Scenario: display waits with timeout for "new data" signal. Prints waiting when nothing arrives.

```cpp
SemaphoreHandle_t newData;  // FreeRTOS type: semaphore ID card (new-data signal)
float sharedTemp = 0;  // written by sensor, read by display only after the signal

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 22.0f;

  for (;;)
  {
    sharedTemp = t;
    xSemaphoreGive(newData);  // FreeRTOS: signal fresh data ready. Wakes the display task
    t = t + 1.0f;
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: block 2000 ms between samples
  }
}

void vDisplayTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    if (xSemaphoreTake(newData, pdMS_TO_TICKS(500)) == pdTRUE)
    {  // FreeRTOS: timed wait 500 ms for the signal
      Serial.print("new temp: ");
      Serial.println(sharedTemp);
    }
    else
    {
      Serial.println("still waiting...");
    }
  }
}

void setup()
{
  Serial.begin(115200);
  newData = xSemaphoreCreateBinary();  // FreeRTOS: create binary semaphore; NULL = failed
  xTaskCreate(vSensorTask, "SENSOR", 2048, NULL, 1, NULL);  // FreeRTOS: create sensor task
  xTaskCreate(vDisplayTask, "DISPLAY", 2048, NULL, 1, NULL);  // FreeRTOS: create display task
}

void loop()
{

}
```

- Status: compiled with Arduino-ESP32 3.3.12 (no hardware test). Safe only because the producer waits 2000 ms; prefer a queue or mutex for shared data.

### Intermediate — Hands-On Practice

- Do: timed take 500 ms. Print "signal" or "timeout".
- Check: prints match the give timing.
- Bug hunt: give, give, take once. Count line shows? Take again. Count line shows?

### Advanced — Blocks Explanation

Block 1 — Counting create line

- xSemaphoreCreateCounting(maxCount, initialCount);
- Token pool. Counts N events.
- Use: producer/consumer event counting.

Block 2 — ISR give line

- xSemaphoreGiveFromISR(name, &woken);
- &woken: kernel writes back if a task woke.
- End ISR with portYIELD_FROM_ISR(woken) if set.
- Use ISR forms only inside interrupt handlers.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
SemaphoreHandle_t pool = xSemaphoreCreateCounting(10, 0);  // FreeRTOS: create counting semaphore (max tokens, starting tokens)
// inside ISR only:
xSemaphoreGiveFromISR(pool, &woken);  // FreeRTOS ISR: give signal from interrupt; &woken = a task woke up
```

- Status: skeleton lines.

### Advanced — API Map

| API                                      | Use                | Level    |
| ---------------------------------------- | ------------------ | -------- |
| `xSemaphoreCreateCounting(max, initial)` | Pool of N tokens   | Advanced |
| `xSemaphoreGiveFromISR(name, &woken)`    | Signal from ISR    | Advanced |
| `vSemaphoreDelete(name)`                 | Free the semaphore | Advanced |

### Advanced — Reference Example

Scenario: pool of 3 free buffers. Tasks take a buffer, use it, return it. Count shows free buffers.

```cpp
SemaphoreHandle_t pool;  // FreeRTOS type: counting semaphore = free-buffer pool

void vProducerTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    xSemaphoreTake(pool, portMAX_DELAY);  // FreeRTOS: take one free buffer. Blocks if none free
    Serial.print("producer used a buffer. free: ");
    Serial.println(uxSemaphoreGetCount(pool));  // FreeRTOS: tokens (free buffers) available now
    vTaskDelay(pdMS_TO_TICKS(400));  // FreeRTOS: block 400 ms while "filling" the buffer
    xSemaphoreGive(pool);  // FreeRTOS: return the buffer to the pool
  }
}

void vConsumerTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    vTaskDelay(pdMS_TO_TICKS(700));  // FreeRTOS: block 700 ms before checking the pool
    xSemaphoreTake(pool, portMAX_DELAY);  // FreeRTOS: take one free buffer. Blocks if none free
    Serial.print("consumer used a buffer. free: ");
    Serial.println(uxSemaphoreGetCount(pool));  // FreeRTOS: tokens (free buffers) available now
    xSemaphoreGive(pool);  // FreeRTOS: return the buffer to the pool
  }
}

void setup()
{
  Serial.begin(115200);
  pool = xSemaphoreCreateCounting(3, 3);  // FreeRTOS: counting semaphore. Max 3 tokens, starts with 3 free
  xTaskCreate(vProducerTask, "PROD", 2048, NULL, 1, NULL);  // FreeRTOS: create producer task
  xTaskCreate(vConsumerTask, "CONS", 2048, NULL, 1, NULL);  // FreeRTOS: create consumer task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Free count moves between 3, 2, 1. Never negative.

### Advanced — Hands-On Practice

- Do: counting semaphore max 10. Give 3 times. Take 3 times with count prints.
- Check: count goes 0 → 3 → 0.

### Check Yourself

- Semaphore vs queue? Semaphore = signal only. Queue = signal plus data.
- Give twice fast. Effect? Binary: still one token. Signals do not stack.

---

## Concept 9 — Mutexes

### Revision

- Mutex = ownership lock. One owner at a time.
- Protects shared data. Example: temperature + humidity pair.
- Binary semaphore is unsafe here. Use a mutex.

### Basic — Blocks Explanation

Block 1 — Variable

- SemaphoreHandle_t name;
- Same handle type as semaphores.
- Different object. Different rules.

Block 2 — Create line

- name = xSemaphoreCreateMutex();
- No arguments.
- Returns handle. NULL = creation failed.
- Create before tasks start.

Block 3 — Lock lines

- xSemaphoreTake(name, ticksToWait); — lock. Blocks if held.
- xSemaphoreGive(name); — unlock.
- Only the owner gives. Always. No exceptions.
- Keep the locked section short.

### Basic — Small Example

```cpp
SemaphoreHandle_t lock;
float tempC = 0, humPct = 0;   // shared pair: update together only

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    xSemaphoreTake(lock, portMAX_DELAY);  // FreeRTOS: take token/lock. pdTRUE = success, pdFALSE = timeout. portMAX_DELAY = sleep until it happens.
    tempC = readTemp(); humPct = readHum();
    xSemaphoreGive(lock);  // FreeRTOS: give token / unlock (mutex rule: owner only).
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}

void vPrintTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    xSemaphoreTake(lock, portMAX_DELAY);  // FreeRTOS: take token/lock. pdTRUE = success, pdFALSE = timeout. portMAX_DELAY = sleep until it happens.
    print(tempC); print(humPct);
    xSemaphoreGive(lock);  // FreeRTOS: give token / unlock (mutex rule: owner only).
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}

void setup()
{
    lock = xSemaphoreCreateMutex(); /* create tasks here */
}  // FreeRTOS: create mutex (ownership lock); NULL = failed
```

- Status: pseudocode sketch — `readTemp()`, `readHum()`, and `print()` are placeholders. See `01_basic/6a_mutexes/` in the repo for a runnable counter demo.

### Basic — API Map

| API                          | Use                   | Level |
| ---------------------------- | --------------------- | ----- |
| `xSemaphoreCreateMutex()`    | Create ownership lock | Basic |
| `xSemaphoreTake(name, wait)` | Lock                  | Basic |
| `xSemaphoreGive(name)`       | Unlock (owner only)   | Basic |

### Basic — Hands-On Practice

- Do: two tasks update/read one shared pair. Protect with a mutex.
- Check: pair values always match. Never half-old, half-new.

### Intermediate — Blocks Explanation

Block 1 — Holder line

- xSemaphoreGetMutexHolder(name) returns the owner handle.
- NULL = nobody owns it.
- Use: debug prints. "Who holds the lock?"

Block 2 — Inheritance points

- Low task holds mutex. High task waits for it.
- Kernel boosts holder priority. Holder finishes fast.
- This stops priority inversion.
- Binary semaphores have no inheritance. That is the danger.

Block 3 — Give rule

- Any task can give a semaphore. Signals have no owner.
- Only the owner can give a mutex.
- Wrong-owner give = undefined mess. Never do it.

### Intermediate — Small Example

```cpp
// Skeleton lines. Fill your own names.
TaskHandle_t owner = xSemaphoreGetMutexHolder(lock);  // FreeRTOS: which task owns the mutex (NULL = free)
if (owner == xTaskGetCurrentTaskHandle())
{
    xSemaphoreGive(lock);
}  // FreeRTOS: give token / unlock (mutex rule: owner only).
```

- Status: skeleton lines.

### Intermediate — API Map

| API                              | Use                  | Level        |
| -------------------------------- | -------------------- | ------------ |
| `xSemaphoreGetMutexHolder(name)` | Current owner handle | Intermediate |

### Intermediate — Reference Example

Scenario: alarm task locks the sensor pair and checks who owns the lock.

```cpp
SemaphoreHandle_t lock;  // FreeRTOS type: mutex ID card (same handle type as semaphores)
float tempC = 0;
float humPct = 0;  // pair: both updated together under the lock, or never
void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 20.0f;

  for (;;)
  {
    xSemaphoreTake(lock, portMAX_DELAY);  // FreeRTOS: lock. Blocks until free
    tempC = t;
    humPct = 100.0f - t * 2.0f;
    xSemaphoreGive(lock);  // FreeRTOS: unlock. Owner only
    t = t + 1.0f;
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms between updates
  }
}

void vAlarmTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  TaskHandle_t self = xTaskGetCurrentTaskHandle();  // FreeRTOS: own handle, for the owner check
  for (;;)
  {
    xSemaphoreTake(lock, portMAX_DELAY);  // FreeRTOS: lock. Blocks until free
    TaskHandle_t owner = xSemaphoreGetMutexHolder(lock);  // FreeRTOS: who owns the lock now (expect: this task)
    if (owner == self)
    {
      float tCopy = tempC;
      float hCopy = humPct;
      xSemaphoreGive(lock);  // FreeRTOS: unlock before Serial.print!
      Serial.print("pair temp=");
      Serial.print(tCopy);
      Serial.print(" hum=");
      Serial.println(hCopy);
    }
    else
    {
      xSemaphoreGive(lock);  // FreeRTOS: unlock if owner check failed
    }
    vTaskDelay(pdMS_TO_TICKS(800));  // FreeRTOS: block 800 ms between checks
  }
}

void setup()
{
  Serial.begin(115200);
  lock = xSemaphoreCreateMutex();  // FreeRTOS: create mutex (ownership lock); NULL = failed
  xTaskCreatePinnedToCore(vSensorTask, "SENSOR", 2048, NULL, 1, NULL, 1); // prio 1, core 1 (dual-core safe)
  xTaskCreatePinnedToCore(vAlarmTask, "ALARM", 2048, NULL, 2, NULL, 1);   // prio 2, core 1
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). temp/hum always match. Hum falls as temp rises.

### Intermediate — Hands-On Practice

- Do: print holder inside and outside the locked section.
- Check: holder = your task inside. NULL outside.

### Advanced — Blocks Explanation

Block 1 — Static create line

- xSemaphoreCreateMutexStatic(&bufferVar);
- Memory supplied by you. No heap use.
- Buffer type: StaticSemaphore_t.

Block 2 — Recursive lines

- xSemaphoreCreateRecursiveMutex();
- xSemaphoreTakeRecursive(name, wait);
- xSemaphoreGiveRecursive(name);
- Owner can lock again. Must unlock the same count.
- Use: same task locks twice. Nested helper calls.

Block 3 — Delete line

- vSemaphoreDelete(name);
- Free the object. Only when unused forever.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
StaticSemaphore_t lockBuffer;  // FreeRTOS type: your memory buffer for a static semaphore/mutex
SemaphoreHandle_t rlock = xSemaphoreCreateRecursiveMutex();  // FreeRTOS: create recursive mutex (owner may lock it again)
xSemaphoreTakeRecursive(rlock, portMAX_DELAY);  // FreeRTOS: recursive lock. pdTRUE = locked, pdFALSE = timeout. portMAX_DELAY = sleep until it happens.
// ... locked ...
xSemaphoreGiveRecursive(rlock);  // FreeRTOS: recursive unlock. Match every take with a give.
```

- Status: skeleton lines.

### Advanced — API Map

| API                                    | Use                  | Level    |
| -------------------------------------- | -------------------- | -------- |
| `xSemaphoreCreateMutexStatic(&buffer)` | Mutex in your memory | Advanced |
| `xSemaphoreCreateRecursiveMutex()`     | Lock again by owner  | Advanced |
| `xSemaphoreTakeRecursive(name, wait)`  | Recursive lock       | Advanced |
| `xSemaphoreGiveRecursive(name)`        | Recursive unlock     | Advanced |
| `vSemaphoreDelete(name)`               | Free the object      | Advanced |

### Advanced — Reference Example

Scenario: helper locks the same mutex again inside an already-locked section. Recursive mutex allows it.

```cpp
SemaphoreHandle_t lock;  // FreeRTOS type: recursive mutex ID card
float tempC = 0;
float humPct = 0;  // pair: safe only under the lock

void readPairLocked()
{
  xSemaphoreTakeRecursive(lock, portMAX_DELAY);  // FreeRTOS: lock again. Same owner allowed (recursive)
  Serial.print("pair temp=");
  Serial.print(tempC);
  Serial.print(" hum=");
  Serial.println(humPct);
  xSemaphoreGiveRecursive(lock);  // FreeRTOS: unlock one level. Match every take
}

void vSensorTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  float t = 20.0f;
  for (;;)
  {
    xSemaphoreTakeRecursive(lock, portMAX_DELAY);  // FreeRTOS: lock the pair for update
    tempC = t;
    humPct = 100.0f - t * 2.0f;
    readPairLocked();  // helper locks again inside the locked section. No deadlock
    xSemaphoreGiveRecursive(lock);  // FreeRTOS: unlock fully
    t = t + 1.0f;
    vTaskDelay(pdMS_TO_TICKS(1000));  // FreeRTOS: block 1000 ms between updates
  }
}

void setup()
{
  Serial.begin(115200);
  lock = xSemaphoreCreateRecursiveMutex();  // FreeRTOS: create recursive mutex; NULL = failed
  xTaskCreate(vSensorTask, "SENSOR", 2048, NULL, 1, NULL);  // FreeRTOS: create sensor task
}

void loop()
{

}
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Helper prints inside the lock. No freeze.

### Advanced — Hands-On Practice

- Do: one task locks recursive mutex twice. Unlocks twice.
- Check: no deadlock. Count returns to zero.

### Check Yourself

- Semaphore or mutex? Signal an event → semaphore. Guard shared data → mutex.
- Who unlocks a mutex? Only the task that locked it.

---

## Concept 10 — Tick

### Revision

- Tick = timer interrupt. Fires every 1 ms by default.
- Kernel wakes due tasks on each tick.
- Delays and timeouts count ticks. Not milliseconds directly.

### Basic — Blocks Explanation

Block 1 — Variable

- TickType_t lastWake;
- Tick-count box. Unsigned.
- Use: store scheduled wake time.

Block 2 — Convert line

- pdMS_TO_TICKS(ms) returns ticks.
- At 1000 Hz: 500 ms = 500 ticks.
- Never pass raw ms to a delay. Units will be wrong.

Block 3 — Delay line

- vTaskDelay(pdMS_TO_TICKS(ms));
- Relative sleep from now.
- You already code this. Every task uses it.

### Basic — Small Example

```cpp
void vBlinkTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    toggleLed();
    vTaskDelay(pdMS_TO_TICKS(500));  // FreeRTOS: convert ms to ticks, then block this task; other tasks run
  }
}
```

- Status: host syntax-checked only.

### Basic — API Map

| API                 | Use            | Level |
| ------------------- | -------------- | ----- |
| `pdMS_TO_TICKS(ms)` | ms → ticks     | Basic |
| `vTaskDelay(ticks)` | Relative block | Basic |

### Basic — Hands-On Practice

- Do: blink by tick delay. 500 ms period.
- Check: raw 500 also works at 1000 Hz. By luck. Convert anyway.

### Intermediate — Blocks Explanation

Block 1 — Periodic line

- vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(period));
- Arg 1 address: kernel reads and updates your variable.
- Wake times stay on schedule. No drift.

Block 2 — Clock line

- xTaskGetTickCount() returns ticks since boot.
- Use: elapsed-time maths. Logging timestamps.

### Intermediate — Small Example

```cpp
// Skeleton loop. Add your own work.
TickType_t lastWake = xTaskGetTickCount();  // FreeRTOS: read kernel tick count (ticks since boot)
for (;;)
{
  readSensor();  // about 3 ms of work
  vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(10));  // FreeRTOS: block on exact schedule. No drift. &lastWake is updated by the kernel
}
```

- Status: skeleton loop.

### Intermediate — API Map

| API                              | Use                      | Level        |
| -------------------------------- | ------------------------ | ------------ |
| `vTaskDelayUntil(&tick, period)` | Drift-free periodic wake | Intermediate |
| `xTaskGetTickCount()`            | Read kernel time         | Intermediate |

### Intermediate — Reference Example

Scenario: sampler measures the real period between starts. Proof of no drift.

```cpp
float readTempSim()
{
    return 24.5f;
}  // pretend sensor job (fast)

void vSampleTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  TickType_t lastWake = xTaskGetTickCount();  // FreeRTOS: schedule starts from current tick count
  TickType_t prevStart = lastWake;  // FreeRTOS type: tick value saved for period maths
  for (;;)
  {
    TickType_t now = xTaskGetTickCount();  // FreeRTOS: start tick of this cycle
    long periodTicks = (long)(now - prevStart);  // basic maths on tick values
    Serial.print("period ticks: ");
    Serial.println(periodTicks);
    prevStart = now;
    readTempSim();
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100));  // FreeRTOS: wake every 100 ms exactly on schedule
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vSampleTask, "SAMPLE", 2048, NULL, 1, NULL);  // FreeRTOS: create sampler task
}

void loop()
{ }
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Ignore the first period line (boot offset). Then all 100.

### Intermediate — Hands-On Practice

- Do: work 3 ms. Period 10 ms. Print start ticks.
- Check: starts at 10, 20, 30 ms spacing.
- Bug hunt: same goal with vTaskDelay. Period becomes 13 ms. Why?

### Advanced — Blocks Explanation

Block 1 — Reverse convert

- pdTICKS_TO_MS(ticks) returns ms.
- Use: human-readable log output.

Block 2 — Rate setting

- configTICK_RATE_HZ = ticks per second.
- Default 1000 here.
- Lower rate: coarser timing. Less interrupt overhead.

Block 3 — Tickless point

- Tickless idle stops the tick interrupt in sleep.
- Saves power.
- Wake sources must be configured. Detail lives in power management.

### Advanced — Small Example

```cpp
// Skeleton lines. Fill your own names.
uint32_t nowMs = pdTICKS_TO_MS(xTaskGetTickCount());  // FreeRTOS: read tick count and convert ticks back to milliseconds
```

- Status: skeleton line.

### Advanced — API Map

| API                    | Use                    | Level    |
| ---------------------- | ---------------------- | -------- |
| `pdTICKS_TO_MS(ticks)` | ticks → ms             | Advanced |
| `configTICK_RATE_HZ`   | Tick frequency setting | Advanced |

### Advanced — Reference Example

Scenario: measure how long a computation takes, in milliseconds.

```cpp
float simCompute()
{
  volatile long s = 0;
  for (long i = 0; i < 400000; i++) { s = s + i; }  // pretend heavy work (basic C loop)
  return (float)s;
}

void vMeasureTask(void *pvParameter)
{
  (void)pvParameter;  // FreeRTOS task parameter: mark unused, so no warning
  for (;;)
  {
    TickType_t t0 = xTaskGetTickCount();  // FreeRTOS: start tick
    simCompute();
    TickType_t t1 = xTaskGetTickCount();  // FreeRTOS: end tick
    uint32_t tookMs = pdTICKS_TO_MS(t1 - t0);  // FreeRTOS: tick difference converted to milliseconds
    Serial.print("compute took ms: ");
    Serial.println(tookMs);
    vTaskDelay(pdMS_TO_TICKS(2000));  // FreeRTOS: block 2000 ms between measurements
  }
}

void setup()
{
  Serial.begin(115200);
  xTaskCreate(vMeasureTask, "MEASURE", 2048, NULL, 1, NULL);  // FreeRTOS: create measure task
}

void loop() { }
```

- Status: not compiled here — run on ESP32 (Arduino IDE). Same work prints nearly the same ms every time.

### Advanced — Hands-On Practice

- Do: print elapsed ms once per second.
- Check: increments by 1000 each print.

### Check Yourself

- Tick does what? Timer interrupt. Wakes due tasks.
- Raw ms in a delay? Wrong units. Always convert.

---

AFTER THE 10 TOPICS

## Further Knowledge

Five bigger topics, in simple words first. Each one shows where it lives in your 10 topics.

### Scheduling

- What it is: rules for choosing which job runs next.
- Why it matters: many jobs share one CPU. Fair turns keep every job on time.
- In your 10 topics: Timing (2), Scheduler (3), Tasks (4), Priorities (6).

### Interrupts

- What it is: a hardware event (button press, timer done) pauses work at once.
- Why it matters: fast reaction. Nothing is missed. No wasteful checking again and again.
- In your 10 topics: interrupt signal ideas appear in Context Switch (5), Queues (7) and Semaphores (8) at Advanced level. Coding interrupts comes step by step, as its own topic.

### Sync & IPC

- Sync means: jobs cooperate safely. No fighting over the same data.
- IPC means: jobs pass data and signals to each other.
- Why it matters: no spoiled data, and the right data reaches the right job.
- In your 10 topics: Queues (7), Semaphores (8), Mutexes (9).

### Memory

- What it is: how chip memory (RAM) is divided between jobs.
- Why it matters: memory is small. Wrong sizes crash programs or waste space.
- In your 10 topics: each task stack (4), stack margin check and fixed-memory queues (Advanced bits).

### Multi-Core

- What it is: ESP32 has two cores — two brains in one chip.
- Why it matters: two jobs can truly run at the same time, one per core.
- In your 10 topics: two cores (1, Advanced) and pinning a task to a core (4, Advanced).

---

## Reference

Datatypes and return constants, the complete API index, the 10-topic summary, and the final capstone — everything in one place.

### Reference — datatypes, API index, summary & capstone

Same content as the study guide appendices. All included.

### Appendix A — FreeRTOS Datatypes & Return Constants

#### A.1 Datatypes

| Type                        | Holds                   | Use it for                            |
| --------------------------- | ----------------------- | ------------------------------------- |
| `BaseType_t`                | Signed status/return    | API results: create, send, take, give |
| `UBaseType_t`               | Unsigned count/priority | Priorities, counts, stack margin      |
| `TickType_t`                | Tick count/duration     | `lastWake`, delays, timeouts          |
| `TaskHandle_t`              | Task ID card            | Store only if you control the task    |
| `QueueHandle_t`             | Queue ID card           | Send/receive target                   |
| `SemaphoreHandle_t`         | Semaphore/mutex ID card | Give/take target. Same type for both  |
| `void *`                    | Generic box/address     | Parameter argument. Cast to real type |
| `uint8_t` / `int` / `float` | Your own data           | Queue items, variables, values        |

#### A.2 Return constants

| Constant  | Value | Used by                                              |
| --------- | ----- | ---------------------------------------------------- |
| `pdPASS`  | 1     | `xTaskCreate` success                                |
| `pdFAIL`  | 0     | `xTaskCreate` failure                                |
| `pdTRUE`  | 1     | Receive/Take/Give success                            |
| `pdFALSE` | 0     | Timeout, full, empty, already-full                   |
| `NULL`    | 0     | Empty handle arg. Creation failed. Nobody owns mutex |

- Copy the documented name. TRUE in capitals is not FreeRTOS. (Both `pdPASS` and `pdTRUE` equal `1`, though `pdTRUE` is the convention for Receive/Take/Give.)
- true / false belong to your own C++ variables only.
- Golden rule: copy the type from the API signature. Never guess.

#### A.3 Timeouts (same three everywhere)

| Value               | Meaning                            |
| ------------------- | ---------------------------------- |
| `0`                 | Check once. Poll mode.             |
| `pdMS_TO_TICKS(ms)` | Wait up to ms.                     |
| `portMAX_DELAY`     | Wait until it happens. No timeout. |

#### A.4 Generalized skeletons

```cpp
// Queue
QueueHandle_t name;
name = xQueueCreate(length, sizeof(itemType));  // FreeRTOS: create queue (length items, item size in bytes); NULL = failed
xQueueSend(name, &item, ticksToWait);  // FreeRTOS: send item. Data is copied into the queue.
xQueueReceive(name, &item, ticksToWait);  // FreeRTOS: receive item. Data is copied into your variable; pdTRUE = got it.
// Task
void taskFunction(void *pvParameter)
{
    for (;;)
    {
        /* work + block */
    }
}
BaseType_t result = xTaskCreate(taskFunction, "taskName", stackSize, parameterValue, priority, handleArg);  // FreeRTOS: create task. Check the result is pdPASS
// Semaphore / mutex
SemaphoreHandle_t name;
name = xSemaphoreCreateBinary();   // or xSemaphoreCreateMutex()
xSemaphoreTake(name, ticksToWait);  // FreeRTOS: take token/lock. pdTRUE = success, pdFALSE = timeout.
xSemaphoreGive(name);  // FreeRTOS: give token / unlock (mutex rule: owner only).
```

### Appendix B — Complete API Index

Every API in the ten API Maps, grouped by topic and level (61 API names). Recall drill: cover a column. Say each API's job and arguments from memory.

| Topic                                    | Basic                                                        | Intermediate                                                         | Advanced                                                                                                                                  |
| ---------------------------------------- | ------------------------------------------------------------ | -------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| 1 — Single-Core Reality                  | —                                                            | —                                                                    | `xPortGetCoreID`                                                                                                                          |
| 2 — Non-Blocking Timing                  | `pdMS_TO_TICKS`, `vTaskDelay`                                | `vTaskDelayUntil`, `xTaskGetTickCount`                               | `pdTICKS_TO_MS`, `configTICK_RATE_HZ`                                                                                                     |
| 3 — Scheduler Automates the Superloop    | `vTaskStartScheduler`                                        | `taskYIELD`, `vTaskDelete`, `vTaskSuspend`, `vTaskResume`            | `eTaskGetState`                                                                                                                           |
| 4 — Task = Infinite Loop + Private Stack | `xTaskCreate`, `pdPASS`, `pdFAIL`                            | `TaskHandle_t`                                                       | `xTaskCreatePinnedToCore`, `uxTaskGetStackHighWaterMark`                                                                                  |
| 5 — Context Switch                       | —                                                            | —                                                                    | `taskYIELD`, `portYIELD_FROM_ISR`                                                                                                         |
| 6 — Priorities & Preemption              | —                                                            | `vTaskPrioritySet`, `uxTaskPriorityGet`, `xTaskGetCurrentTaskHandle` | `configMAX_PRIORITIES`                                                                                                                    |
| 7 — Queues                               | `xQueueCreate`, `xQueueSend`, `xQueueReceive`                | `portMAX_DELAY`, `xQueuePeek`, `uxQueueMessagesWaiting`              | `xQueueOverwrite`, `xQueueSendToFront`, `xQueueReset`, `vQueueDelete`, `xQueueCreateStatic`, `xQueueSendFromISR`, `xQueueReceiveFromISR`  |
| 8 — Semaphores                           | `xSemaphoreCreateBinary`, `xSemaphoreGive`, `xSemaphoreTake` | `xSemaphoreTake`, `uxSemaphoreGetCount`                              | `xSemaphoreCreateCounting`, `xSemaphoreGiveFromISR`, `vSemaphoreDelete`                                                                   |
| 9 — Mutexes                              | `xSemaphoreCreateMutex`, `xSemaphoreTake`, `xSemaphoreGive`  | `xSemaphoreGetMutexHolder`                                           | `xSemaphoreCreateMutexStatic`, `xSemaphoreCreateRecursiveMutex`, `xSemaphoreTakeRecursive`, `xSemaphoreGiveRecursive`, `vSemaphoreDelete` |
| 10 — Tick                                | `pdMS_TO_TICKS`, `vTaskDelay`                                | `vTaskDelayUntil`, `xTaskGetTickCount`                               | `pdTICKS_TO_MS`, `configTICK_RATE_HZ`                                                                                                     |

### Final Summary — All 10 at a Glance

| #   | Concept        | One-line meaning                       | Status            |
| --- | -------------- | -------------------------------------- | ----------------- |
| 1   | Single-core    | One instruction stream at a time       | Included          |
| 2   | Non-blocking   | Check time. Never sleep-loop           | Coded by learner  |
| 3   | Scheduler      | Kernel decides who runs next           | Coded by learner  |
| 4   | Tasks          | Infinite loop + own stack + priority   | Coded by learner  |
| 5   | Context switch | Kernel saves/restores registers + SP   | Included          |
| 6   | Priorities     | Higher number preempts lower           | Included          |
| 7   | Queues         | Copied-data mailbox, FIFO              | Coded by learner  |
| 8   | Semaphores     | Event-token signalling                 | Exercise assigned |
| 9   | Mutexes        | Ownership lock for shared resource     | Included          |
| 10  | Tick           | 1 ms kernel heartbeat. Delays/timeouts | Included          |

How to use: Concepts in order 1 → 10. Inside each: Basic, then Intermediate, then Advanced. Code the core APIs yourself, one task at a time. Use every level in the capstone.

### Final Capstone — Requirements Only

Goal: ESP32 sensor-alert system. You design everything.

- Read temperature on an exact period. No drift.
- LED alert: ≥30°C fast blink · 25–29°C slow blink · <25°C off.
- Button press toggles alert mute. Muted = LED off. Sensing continues.
- No busy-spinning. Every task blocks: delay, queue, or semaphore.
- Shared temperature is never read half-written.
- Consumer reacts to fresh readings. No stale polling.
- Sensor failure and queue timeouts: define visible behaviour. Implement it.
- Priorities and stack sizes: pick values. Write one-line reasons.
- Deliverable: full sketch + design table (task | priority | stack | waits on | shares) before review.

Solution hidden until you ask. Teacher reviews your design table first, then your code.

---

## Using this with the single file

- Single file: `TickZero-FreeRTOS-Single-File.html` contains this same course (Overview + 10 topics + Further Knowledge + Reference) in one portable file with all fonts/themes embedded. Double-click to open — no server needed.
- This guide (`FreeRTOS-10-Concepts-Study-Guide.md`) is the same content in document form — one copy of each, no duplicates.
