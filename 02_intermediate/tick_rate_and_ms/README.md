# Intermediate Lab — Tick Rate & Millisecond Conversion

Converts kernel tick counts back to human-readable milliseconds using `pdTICKS_TO_MS()` and prints `configTICK_RATE_HZ`.

## Concept Explanation *(from Study Guide — Concepts 2 & 4: Non-Blocking Timing & Tick, Part 0)*
- `configTICK_RATE_HZ` defines how many RTOS ticks occur per second (`1000` by default on ESP32 Arduino, so `1 tick = 1 ms`).
- `pdMS_TO_TICKS(ms)` converts **milliseconds → ticks**.
- `pdTICKS_TO_MS(ticks)` converts **ticks → milliseconds** for logging timestamps or elapsed times.

## Predict
Before uploading, answer:
1. If `configTICK_RATE_HZ` is `1000`, how do `ticks` and `uptime ms` compare on each line?
2. Roughly how much does `uptime ms` increase between consecutive prints?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  configTICK_RATE_HZ = 1000
  ticks = <t0>  |  uptime ms = <t0>
  ticks = <t0+1000>  |  uptime ms = <t0+1000>
  ```

## Why
- Using `pdMS_TO_TICKS()` and `pdTICKS_TO_MS()` keeps your timing code portable even if a project changes `configTICK_RATE_HZ` (for example, to `100` Hz where `1 tick = 10 ms`).

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `vTaskDelay(pdMS_TO_TICKS(1000))` to `vTaskDelay(pdMS_TO_TICKS(250))`:**
   - *Predicted result:* Both `ticks` and `uptime ms` step by roughly `250` per line (slightly more if Serial work takes a tick).

## Practice
Try the matching exercises in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)**.

- **Next →** [task_yield_and_delete](../task_yield_and_delete/README.md)
