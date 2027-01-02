# Lab — Traffic Light with Helper Function (Optional, for Later)

> **Optional, for later.** Start with the main beginner path (`superloop` → `1a` → `2a` → `3a` → `4a` → `5a` → `6a`). Come back here to practice clean helper functions.

Refactors `traffic_light_timing/` by moving the three `digitalWrite()` calls into a single reusable helper function: `setTrafficLights(green, yellow, red)`. Reuses only `1a` APIs (`xTaskCreate` + `vTaskDelay`).

## Concept Explanation *(reuses Concepts 2 & 4 — Non-Blocking Timing & Tick, Part 0)*
- No new FreeRTOS API is introduced here — the task still uses `vTaskDelay(pdMS_TO_TICKS(ms))` to block for each light phase while the scheduler remains free.
- Moving repeated `digitalWrite()` calls into `setTrafficLights(green, yellow, red)` keeps the `for (;;)` task loop focused on **timing and state order** instead of repeating hardware pin boilerplate.

## Predict
Before uploading, answer:
1. Does extracting `setTrafficLights(greenState, yellowState, redState)` change the LED timing compared to `traffic_light_timing.ino`?
2. Which LED turns ON when `setTrafficLights(LOW, HIGH, LOW)` is called?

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

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Swap `yellowState` and `redState` in `setTrafficLights()`'s `digitalWrite()` calls:**
   - *Predicted result:* Yellow and Red swap durations (`1 s` Red, `5 s` Yellow) — showing how centralizing pin logic affects every state at once.
2. **Call `setTrafficLights(HIGH, HIGH, HIGH);` during Yellow:**
   - *Predicted result:* All three LEDs light up together for `1 s` before switching to Red.

- **Next →** [core_id](../core_id/README.md) — see which ESP32 core runs each unpinned task!
