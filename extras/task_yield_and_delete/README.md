# Intermediate Lab — Cooperative Yield & Task Delete

Shows how a one-shot task cleans itself up with `vTaskDelete(NULL)` and how equal-priority tasks voluntarily share the CPU with `taskYIELD()`.

## Concept Explanation *(from Study Guide — Concept 3: Scheduler Automates the Superloop, Part 0)*
- `taskYIELD()` offers the CPU once to another ready task at equal or higher priority.
- `vTaskDelete(handle)` ends a task and marks its stack memory to be freed by the Idle task (`NULL` deletes the calling task).
- **Never return** from a task function — call `vTaskDelete(NULL)` if a task finishes its job.

## Predict
Before uploading, answer:
1. How many times does `"Temp task run #..."` print before it deletes itself?
2. After `vTempTask` calls `vTaskDelete(NULL)`, do `YieldA` and `YieldB` keep running?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Temp task run #1
  YieldA yielding CPU
  YieldB yielding CPU
  ...
  Temp task run #5
  Temp task deleting itself...
  YieldA yielding CPU
  YieldB yielding CPU
  ```

## Why
- When a task calls `vTaskDelete(NULL)`, the scheduler removes it permanently and the Idle task frees its stack (another reason never to starve Idle).

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Comment out `vTaskDelete(NULL);` in `vTempTask`:**
   - *Predicted result:* `vTempTask` returns off the end of its function — illegal in FreeRTOS and causes an abort/reset!

## Practice
Try the matching exercises in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)**.

- **Next →** [3b_task_priority_get_set](../../02_intermediate/3b_task_priority_get_set/README.md)
