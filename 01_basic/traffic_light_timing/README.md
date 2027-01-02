# Lab — Traffic Light Timing (Optional, for Later)

> **Optional, for later.** Start with the main beginner path (`superloop` → `1a` → `2a` → `3a` → `4a` → `5a` → `6a`). Come back here for extra multi-LED practice.

Implements a standard **Green → Yellow → Red** traffic light sequence inside a FreeRTOS task using only the `1a` APIs (`xTaskCreate` + `vTaskDelay`).

## Concept Explanation *(from Study Guide — Concepts 2 & 4: Non-Blocking Timing & Tick, Part 0)*
- Busy-waiting wastes CPU while doing nothing. A task should **block on time** so other tasks can use the CPU.
- FreeRTOS counts time in **ticks** (a timer interrupt firing every **1 ms** by default on ESP32 Arduino, `configTICK_RATE_HZ = 1000`).

**Block 1 — Convert milliseconds to ticks:**
```cpp
pdMS_TO_TICKS(ms) // returns TickType_t (500 ms -> 500 ticks at 1000 Hz)
```
- Always convert with `pdMS_TO_TICKS()` instead of passing raw numbers.

**Block 2 — Non-blocking delay:**
```cpp
vTaskDelay(pdMS_TO_TICKS(ms));
```
- Takes one argument (how long to sleep) and returns nothing.
- The task moves to **Blocked** so other ready tasks can run.

## Predict
Before uploading, answer:
1. How many seconds does one complete **Green → Yellow → Red** cycle take?
2. At any instant, how many of the three LEDs (`GPIO 4`, `GPIO 2`, `GPIO 5`) are `HIGH`?
3. While the Red LED waits inside `vTaskDelay(pdMS_TO_TICKS(5000))`, is the CPU busy-waiting or free for other tasks?

## Wiring
| LED | ESP32 Pin | Duration |
| :--- | :--- | :---: |
| Green | `GPIO 4` | 3 s |
| Yellow | `GPIO 2` | 1 s |
| Red | `GPIO 5` | 5 s |

## Key FreeRTOS APIs
- `xTaskCreate()` — spawns `vTrafficTask`
- `vTaskDelay(pdMS_TO_TICKS(ms))` — holds each light state without blocking the scheduler

## Status
- Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Expected Output *(not tested on hardware)*
- **Hardware:** Cycles continuously: Green (3 s) → Yellow (1 s) → Red (5 s). Only one LED is ON at a time (no Serial output).

## How It Works
Every state explicitly sets all three LEDs (`HIGH`/`LOW`) before calling `vTaskDelay()`. See **[traffic_light_helper/](../traffic_light_helper/README.md)** for a cleaner refactored version using a helper function.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Comment out `digitalWrite(greenLED, LOW);` inside the Yellow state:**
   - *Predicted result:* Green stays ON alongside Yellow during the `1 s` Yellow phase instead of turning OFF cleanly.
2. **Replace `vTaskDelay(pdMS_TO_TICKS(5000));` with `vTaskDelay(5000);`:**
   - *Predicted result:* It happens to still wait `5 s` only because `configTICK_RATE_HZ` is `1000` Hz on ESP32 Arduino — if tick rate changes, the timing breaks silently.

- **Next →** [traffic_light_helper](../traffic_light_helper/README.md)
