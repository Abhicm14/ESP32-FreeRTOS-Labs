# Lab 3a — Priorities & Preemption (Basic)

Shows how a higher-priority task (`2`) preempts a lower-priority task (`1`) on **Core 1** until it blocks.

![Priorities and Preemption on Core 1](priorities_preemption_3a.png)

## Problem
If an urgent sensor task and a low-priority LED task share one CPU core, how do you make sure the urgent task always gets the CPU immediately?

## Predict
Before uploading, answer:
1. On ESP32 FreeRTOS, does a **higher** priority number mean more important or less important?
2. While `vHighTask` (priority `2`) runs its `500 ms` busy loop, will `LOW (priority 1) running` print?
3. What happens to `vLowTask` the instant `vHighTask` calls `vTaskDelay(pdMS_TO_TICKS(1500))`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (onboard LED on `GPIO 2`).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3` (onboard LED blinked).
- **Serial Monitor:** `115200` baud.
- **Expected output *(passed on hardware)*:**
  ```text
  >>> HIGH (priority 2) takes CPU
  <<< HIGH (priority 2) done
  LOW (priority 1) running
  LOW (priority 1) running
  LOW (priority 1) running
  LOW (priority 1) running
  LOW (priority 1) running
  >>> HIGH (priority 2) takes CPU
  <<< HIGH (priority 2) done
  ```

## Why
- Priority is argument 5 of `xTaskCreatePinnedToCore()` (`0` is reserved for the Idle task; higher number = higher priority).
- Both tasks are pinned to **Core 1** with `2048`-**byte** stacks so they compete for one CPU core.
- The `500 ms` busy loop uses `xTaskGetTickCount()` rather than Arduino `delay(500)` because on ESP32 Arduino `delay()` calls `vTaskDelay()` internally, which would block and let `vLowTask` run instead of demonstrating preemption.
- Once `vHighTask` blocks for `1500 ms`, `vLowTask` resumes cleanly every `300 ms`.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Swap the priorities** (`vLowTask` = `2`, `vHighTask` = `1`):
   - *Predicted result:* `LOW (priority 1) running` keeps printing every `300 ms` right between `>>> HIGH` and `<<< HIGH` because `vLowTask` now preempts `vHighTask`.
2. **Replace the `while` tick loop with `delay(500)`:**
   - *Predicted result:* `LOW` prints during the `500 ms` wait because `delay()` yields to FreeRTOS via `vTaskDelay()`.

- **Next →** [4a_queues](../4a_queues/README.md)
