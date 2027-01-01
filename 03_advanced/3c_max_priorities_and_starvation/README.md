# Lab 3c — Max Priorities & Starvation

Prints `configMAX_PRIORITIES` (`25` on ESP32 Arduino → valid priorities `0..24`) and demonstrates why every high-priority task **must block somewhere** to avoid starving lower-priority tasks.

## Concept Explanation *(from Study Guide — Concept 3c: Priorities & Preemption, Part 3)*
- `configMAX_PRIORITIES` sets the number of priority levels (`25` on ESP32 Arduino: `0` is shared with Idle, `24` is highest).
- Avoid hogging priority `24` or Core `0`, where Wi-Fi/BT and system tasks live.
- Every task must block (`vTaskDelay`, queue, semaphore, or mutex) — otherwise lower-priority tasks never run (**starvation**).

## Predict
Before uploading, answer:
1. With `URGENT_BLOCKS = true`, does `"alive"` still print every `2 s` even though `URGENT` has priority `3 > 1`?
2. What happens to `"alive"` if you change `URGENT_BLOCKS` to `false` (removing `URGENT`'s delay on Core `1`)?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware, `URGENT_BLOCKS = true`)*:**
  ```text
  configMAX_PRIORITIES = 25
  urgent check
  alive
  urgent check
  urgent check
  alive
  ```

## Why
- While `URGENT` sleeps for `1000 ms`, the scheduler hands Core `1` to `HEART` (`alive`) and Idle.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Set `const bool URGENT_BLOCKS = false;`:**
   - *Predicted result:* `HEART` stops printing `"alive"` completely because `URGENT` (`prio 3`) never yields Core `1` (a task watchdog warning/reset may also occur depending on IDLE1 WDT settings).

## Practice
Try the matching exercises in **[practice_questions/03_priorities/PRACTICE.md](../../practice_questions/03_priorities/PRACTICE.md)**.

- **Next →** [4c_queue_advanced_apis](../4c_queue_advanced_apis/README.md)
