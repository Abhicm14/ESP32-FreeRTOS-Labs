# Lab 2b — Context Switch Block Points (Intermediate)

Shows **exactly when** FreeRTOS switches tasks in real programs: whenever a task hits a **blocking call** (not by polling in a delay loop).

![Context Switches Happen at Block Points](context_switch_block_points_2b.png)

## Concept Explanation *(from Study Guide — Concept 2b: Switch Triggers, Part 2)*
- In real FreeRTOS programs, context switches happen mostly at **blocking points** — not from manual polling loops.

**When the kernel switches tasks:**
1. A running task **blocks** on a delay, queue wait, semaphore wait, or mutex.
2. A running task voluntarily calls `taskYIELD()`.
3. A **tick interrupt** or event wakes a higher-priority task (preemption).

On ESP32, pinning both tasks to **Core 1** lets you observe the instant switch from `vSensorTask` (priority `1`) to `vDisplayTask` (priority `2`) the moment `xQueueSend()` puts data into the queue.

## Predict
Before uploading, answer:
1. In `setup()`, `vSensorTask` has priority `1` and `vDisplayTask` has priority `2`, both on **Core 1**. Does `"Display wakes:"` print *before* or *after* `vSensorTask` calls `vTaskDelay(pdMS_TO_TICKS(1000))`?
2. How much CPU does `vDisplayTask` consume while waiting on an empty `tempQueue` with `portMAX_DELAY`?

## Hardware
Standalone ESP32-DevKitC (no wiring needed — Serial Monitor at `115200` baud).

## Plain-Text Explanation (Step by Step)
1. **Before data arrives:** `vDisplayTask` calls `xQueueReceive(tempQueue, &temp, portMAX_DELAY)`. Because the queue is empty, it **blocks (sleeps)** using **0% CPU**.
2. **Sensor sends data:** `vSensorTask` prepares `temp` (`24.0`, `24.5`, `25.0`, ...) and calls `xQueueSend(tempQueue, &temp, portMAX_DELAY)` (**Switch Point 1**).
3. **Instant switch on Core 1:** Both tasks are pinned to **Core 1** using `xTaskCreatePinnedToCore(..., 1)` so they share one CPU core. Because `vDisplayTask` has priority `2` (higher than Sensor's `1`), the kernel immediately preempts Sensor and switches straight to Display **the moment the item enters the queue**.
4. **Display prints & sleeps again:** Display prints `Display wakes: 24.0`, loops back to `xQueueReceive(..., portMAX_DELAY)` (**Switch Point 3**), and immediately goes back to sleep.
5. **Sensor sleeps:** Control returns to Sensor, which calls `vTaskDelay(1000 ms)` (**Switch Point 2**), freeing the CPU for a full second.

## Simple Text Flow
```text
Sensor (prio 1) --[xQueueSend]--> [ tempQueue ] --[instant wake]--> Display (prio 2)
      |                                                                    |
  vTaskDelay(1000)                                           xQueueReceive(portMAX_DELAY)
  (Switch Point 2)                                           (Switch Point 3: 0% CPU sleep)
```

## Expected Serial Output (`115200` baud)
```text
Sensor sends: 24.00
Display wakes: 24.00
Sensor sends: 24.50
Display wakes: 24.50
Sensor sends: 25.00
Display wakes: 25.00
```

## Polling vs Blocking
- **Polling (slow & wasteful):** checking `xQueueReceive(..., 0)` every `200 ms` wastes CPU and reacts up to `200 ms` late.
- **Blocking (RTOS way):** waiting with `portMAX_DELAY` uses `0%` CPU and wakes instantaneously when data arrives.

*Note: Ready-to-compile Arduino IDE example (ESP32 DevKit) — not yet verified on hardware.*

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `vDisplayTask` priority from `2` to `1` (same as `vSensorTask`):**
   - *Predicted result:* `vDisplayTask` no longer guarantees preempting `vSensorTask` right inside `xQueueSend()`; both share Core `1` at equal priority.
2. **Replace `portMAX_DELAY` in `xQueueReceive()` with `0`:**
   - *Predicted result:* `vDisplayTask` never blocks, spinning continuously (polling) on Core `1` and starving `vSensorTask` (`prio 1`) completely because `vDisplayTask` has higher priority (`2`).

## Practice
Try the matching exercises in **[practice_questions/02_context_switch/PRACTICE.md](../../practice_questions/02_context_switch/PRACTICE.md)** (see Concept 2b).

- **Next →** [3b_task_priority_get_set](../3b_task_priority_get_set/README.md)
