# Intermediate Lab 01 — Exact Timing APIs

Demonstrates the difference between **relative delay** (`vTaskDelay`) and **fixed-period scheduling** (`vTaskDelayUntil`) using `xTaskGetTickCount()`.

- **Simulation:** [ewsim.io project #132](https://ewsim.io/projects/132)
- **Hardware:** Standalone ESP32-DevKitC (Serial output only)

## Key FreeRTOS APIs
- `xTaskGetTickCount()` — reads the current RTOS tick count
- `vTaskDelay(pdMS_TO_TICKS(300))` — relative sleep from *now*
- `vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(1000))` — wakes on an exact 1000 ms period without cumulative drift

## Expected Serial Output (`115200` baud)
```text
0
1000
2000
3000
```
*(Exact spacing of `1000` ticks at a 1000 Hz tick rate — the extra 300 ms work/delay inside the loop does NOT push the next wake time to 1300 ms!)*

## How It Works
`lastWake` is initialized once before the loop and automatically updated by `vTaskDelayUntil()`. Even when the task spends 300 ms working, the loop stays locked to a 1000 ms schedule.
