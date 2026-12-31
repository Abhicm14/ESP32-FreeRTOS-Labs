# Lab 3a — Priorities & Preemption (Basic)

Shows **why priority numbers matter**: a higher-priority task takes the CPU away from a lower-priority task until it blocks.

![Priorities and Preemption on Core 1](priorities_preemption_3a.png)

## Hardware
Standalone ESP32-DevKitC (onboard LED on `GPIO 2`, Serial Monitor at `115200` baud).

## Plain-Text Explanation (Step by Step)
1. **Priority is argument 5** in `xTaskCreate()` / `xTaskCreatePinnedToCore()`.
2. On ESP32 FreeRTOS, **higher number = more important** (`0` is the Idle task; user tasks start at `1`).
3. Both tasks are pinned to **Core 1** so they share **one** CPU core instead of running side-by-side on two cores.
4. `vHighTask` (priority `2`) wakes every `1500 ms`, runs short busy work for `500 ms`, then calls `vTaskDelay(1500 ms)`.
5. While `vHighTask` is busy, `vLowTask` (priority `1`) is **preempted** (paused). It cannot toggle the LED or print until `vHighTask` blocks.
6. The moment `vHighTask` blocks, `vLowTask` resumes cleanly and prints every `300 ms`.

*(Why the short `while` loop instead of `delay(500)`? On ESP32 Arduino, `delay()` calls `vTaskDelay()` internally, which would let `vLowTask` run instead of demonstrating preemption.)*

## Simple Text Timeline (Core 1)
```text
0 - 500 ms     : HIGH (prio 2) owns Core 1  | LOW (prio 1) is PAUSED
500 - 2000 ms  : HIGH blocks for 1500 ms    | LOW runs every 300 ms
2000 - 2500 ms : HIGH (prio 2) preempts     | LOW (prio 1) is PAUSED again
```

## Expected Serial Output (`115200` baud)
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

## Quick Experiment
Swap the priorities (`1` ↔ `2`) and re-upload. Now `LOW` keeps printing every `300 ms` right in the middle of `HIGH`'s work!

*Note: Ready-to-compile Arduino IDE example (ESP32 DevKit).*
