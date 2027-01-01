# Lab — Traffic Light with Helper Function (Basic)

Refactors `traffic_light_timing/` by moving the three `digitalWrite()` calls into a single reusable helper function: `setTrafficLights(green, yellow, red)`. Reuses only `1a` APIs (`xTaskCreate` + `vTaskDelay`).

## Concept Explanation *(reuses Concepts 2 & 4 — Non-Blocking Timing & Tick, Part 0)*
- No new FreeRTOS API is introduced here — the task still uses `vTaskDelay(pdMS_TO_TICKS(ms))` to block for each light phase while the scheduler remains free.
- Moving repeated `digitalWrite()` calls into `setTrafficLights(green, yellow, red)` keeps the `for (;;)` task loop focused on **timing and state order** instead of repeating hardware pin boilerplate.

## Wiring
| LED | ESP32 Pin | Duration |
| :--- | :--- | :---: |
| Green | `GPIO 4` | 3 s |
| Yellow | `GPIO 2` | 1 s |
| Red | `GPIO 5` | 5 s |

## Status
- Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Expected Output *(not tested on hardware)*
- **Hardware:** Identical to `traffic_light_timing/` — Green (3 s) → Yellow (1 s) → Red (5 s) continuously.

## Why This Matters
Extracting repetitive hardware updates into a helper function makes the task loop much easier to read, modify, and maintain — especially when adding states (e.g., pedestrian walk, flashing yellow, or fault mode).

- **Next →** [core_id](../core_id/README.md) — see which ESP32 core runs each unpinned task!
