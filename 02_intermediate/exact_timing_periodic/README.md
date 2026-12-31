# Intermediate Lab — Exact Periodic Timing (`vTaskDelayUntil`)

Demonstrates the difference between **relative delay** (`vTaskDelay`) and **fixed-period scheduling** (`vTaskDelayUntil`) using `xTaskGetTickCount()`.

- **Hardware:** Standalone ESP32-DevKitC (Serial output only)
- **Status:** Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Concept Explanation *(from Study Guide — Concepts 2 & 10 Intermediate: Exact Periodic Timing)*
- `vTaskDelay(1000)` waits **from the moment you call it** — so if your work takes `300 ms`, the real period drifts to `1300 ms`.
- `vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000))` wakes on an **exact schedule** with zero cumulative drift.

**Block 1 — Initialize the start timestamp:**
```cpp
TickType_t lastWake = xTaskGetTickCount(); // ticks since boot (1 tick = 1 ms at 1000 Hz)
```
**Block 2 — Sleep until the next fixed boundary:**
```cpp
vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000)); // kernel updates &lastWake automatically
```

## Key FreeRTOS APIs
- `xTaskGetTickCount()` — reads the current RTOS tick count
- `vTaskDelay(pdMS_TO_TICKS(300))` — relative sleep from *now*
- `vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000))` — wakes on an exact 1000 ms period without cumulative drift

## Expected Serial Output (`115200` baud)
```text
<t0>
<t0 + 1000>
<t0 + 2000>
<t0 + 3000>
```
*(The first tick count `<t0>` may **not** be `0` because some ticks elapse during boot before `vtimeTask` starts. For example, if `<t0>` is `12`, you'll see `12`, `1012`, `2012`, `3012` — spacing stays locked to `1000` ticks at 1000 Hz, and the extra `300 ms` delay inside the loop does NOT push the next wake time to `+1300`!)*

## How It Works
`lastWake` is initialized once before the loop and automatically updated by `vTaskDelayUntil()`. Even when the task spends 300 ms working, the loop stays locked to a 1000 ms schedule.

- **Next →** [task_control_suspend_resume](../task_control_suspend_resume/README.md)
