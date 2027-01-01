# Lab 5b — Semaphore Count Inspection & Timed Take

Demonstrates **timed waits** (`xSemaphoreTake(sem, pdMS_TO_TICKS(700))`) and inspecting a semaphore's current token count using `uxSemaphoreGetCount()`.

## Concept Explanation *(from Study Guide — Concept 5b: Semaphores, Part 2)*
- Passing `pdMS_TO_TICKS(ms)` instead of `portMAX_DELAY` lets a waiting task wake up on **timeout** to report an error or run fallback logic.
- `uxSemaphoreGetCount(sem)` returns the number of tokens available right now (`0` or `1` for a binary semaphore).

## Predict
Before uploading, answer:
1. `vGiverTask` signals every `2000 ms`, while `vTakerTask` waits up to `700 ms`. Will `Timeout` print between gives?
2. What is the maximum value `uxSemaphoreGetCount(eventSem)` can ever return for a binary semaphore?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  After Give, count = 1
    Taken! count = 0
    Timeout (no event in 700 ms)
    Timeout (no event in 700 ms)
  After Give, count = 1
    Taken! count = 0
  ```
  *(On unpinned cores, `Taken!` may occasionally consume the token before `After Give` reads `count`, printing `After Give, count = 0`.)*

## Why
- `xSemaphoreTake()` returns `pdTRUE` when a token is taken and `pdFALSE` when the `700 ms` timeout expires.
- Always check the return value before acting — acting after a timeout would treat a missing event as real!

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `pdMS_TO_TICKS(700)` with `portMAX_DELAY`:**
   - *Predicted result:* `Timeout` never prints; `vTakerTask` sleeps silently at 0% CPU until each `2 s` give.
2. **Replace `pdMS_TO_TICKS(700)` with `0` (polling):**
   - *Predicted result:* `vTakerTask` never blocks, flooding Serial with `Timeout` lines continuously and starving lower-priority work on its core.

## Practice
Try the matching exercises in **[practice_questions/05_semaphores/PRACTICE.md](../../practice_questions/05_semaphores/PRACTICE.md)**.

- **Next →** [6b_mutex_holder_and_inheritance](../6b_mutex_holder_and_inheritance/README.md)
