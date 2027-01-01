# Intermediate Lab — Task Control (`vTaskSuspend` / `vTaskResume`)

Demonstrates saving a task handle (`TaskHandle_t`) so a **control task** can pause and resume a **logging task** at fixed intervals.

- **Hardware:** Standalone ESP32-DevKitC (Serial output only)
- **Status:** Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Concept Explanation *(from Study Guide — Concept 3: Scheduler Task Control, Part 0)*
- Saving a task's **`TaskHandle_t`** lets another task pause, wake, or inspect it at runtime.

**Control lines (handle passed by value — no `&`):**
- `vTaskSuspend(taskHandle);` — moves the task to **Suspended** (uses 0% CPU and cannot run).
- `vTaskResume(taskHandle);` — moves the suspended task back to **Ready**.
- `taskYIELD();` — voluntarily offers the CPU to an equal-priority ready task once.
- `vTaskDelete(taskHandle);` — ends a task and frees its stack (`NULL` = self).

## Predict
Before uploading, answer:
1. `vloggingTask` prints `"Logging...."` every `500 ms` while `vcontrolTask` waits `3000 ms` before calling `vTaskSuspend(loggerHandler)`. Roughly how many `"Logging...."` lines print before `"Logging Paused..."`?
2. What prints during the `3000 ms` while `vloggingTask` is suspended?
3. What happens when `vcontrolTask` calls `vTaskResume(loggerHandler)`?

## Key FreeRTOS APIs
- `TaskHandle_t loggerHandler` — stores reference to `vloggingTask`
- `vTaskSuspend(loggerHandler)` — moves the logging task into the **Suspended** state
- `vTaskResume(loggerHandler)` — returns it to the **Ready** state
- `vTaskDelayUntil()` — drift-free 500 ms logging and 3 s control intervals

## Expected Serial Output (`115200` baud)
```text
Logging....
Logging....
Logging....
Logging....
Logging....
Logging....
Logging Paused...
(3 s silence)
Logging Resumed...
Logging....
Logging....
```

## How It Works
Passing `&loggerHandler` as the last argument of `xTaskCreate()` gives `vcontrolTask` explicit control over `vloggingTask`. While suspended, the logger uses 0% CPU and does not run until `vTaskResume()` is called.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Comment out `vTaskResume(loggerHandler);`:**
   - *Predicted result:* `vloggingTask` stays permanently in the **Suspended** state after the first pause; `"Logging...."` never returns even though `vcontrolTask` prints `"Logging Resumed..."`.
2. **Pass `NULL` instead of `&loggerHandler` to `xTaskCreate(vloggingTask, ...)`:**
   - *Predicted result:* `loggerHandler` stays `NULL` (global zero-init), so `vTaskSuspend(NULL)` suspends **`vcontrolTask` itself** — stopping control forever while `vloggingTask` keeps logging!

## Practice
Try the matching exercises in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)** (see Task Control).

- **Next →** [tick_rate_and_ms](../tick_rate_and_ms/README.md)
