# Intermediate Lab — Task Control (`vTaskSuspend` / `vTaskResume`)

Demonstrates saving a task handle (`TaskHandle_t`) so a **control task** can pause and resume a **logging task** at fixed intervals.

- **Hardware:** Standalone ESP32-DevKitC (Serial output only)
- **Status:** Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Concept Explanation *(from Study Guide — Concept 3 Intermediate: Scheduler Task Control)*
- Saving a task's **`TaskHandle_t`** lets another task pause, wake, or inspect it at runtime.

**Control lines (handle passed by value — no `&`):**
- `vTaskSuspend(taskHandle);` — moves the task to **Suspended** (uses 0% CPU and cannot run).
- `vTaskResume(taskHandle);` — moves the suspended task back to **Ready**.
- `taskYIELD();` — voluntarily offers the CPU to an equal-priority ready task once.
- `vTaskDelete(taskHandle);` — ends a task and frees its stack (`NULL` = self).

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

- **Next →** [ROADMAP](../../ROADMAP.md) — see upcoming Intermediate & Advanced labs and applied projects!
