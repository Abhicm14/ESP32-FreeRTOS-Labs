# Lab 5c — Counting Semaphore & `FromISR`

Counts multiple rapid button/interrupt events (up to `5`) using `xSemaphoreCreateCounting(5, 0)` and `xSemaphoreGiveFromISR()`, unlike a binary semaphore that collapses extra gives into `1`.

## Concept Explanation *(from Study Guide — Concept 5c: Semaphores, Part 3)*
- A **counting semaphore** tracks `0..maxCount` tokens — ideal for burst events or managing a fixed pool of resources.
- `xSemaphoreGiveFromISR()` increments the count safely inside an ISR (`portYIELD_FROM_ISR(woken)` wakes a higher-priority task immediately).
- `vSemaphoreDelete(sem)` frees a semaphore's heap memory once no task uses it.

## Predict
Before uploading, answer:
1. If you press the button `3` times rapidly while `vConsumerTask` sleeps `1000 ms`, how many events get handled (versus a binary semaphore)?
2. What happens to a `6th` press while the count is already at `maxCount = 5`?

## Run
- **Wiring:** Pushbutton between `GPIO 4` and `3.3V` (`INPUT_PULLDOWN`).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware — real switches may bounce without debounce)*:**
  ```text
  Handled 1 event | queued remaining = 0
  ```
  *(Plus one line per rising-edge press, showing any accumulated backlog in `queued remaining`.)*

## Why
- Each `xSemaphoreGiveFromISR()` increments the counter up to `5` instead of discarding repeats, so slow tasks can catch up cleanly on burst events.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `xSemaphoreCreateCounting(5, 0)` with `xSemaphoreCreateBinary()`:**
   - *Predicted result:* Rapid presses while `vConsumerTask` sleeps `1000 ms` collapse into at most `1` extra wake (`remaining` is always `0`).

## Practice
Try the matching exercises in **[practice_questions/05_semaphores/PRACTICE.md](../../practice_questions/05_semaphores/PRACTICE.md)**.

- **Next →** [6c_recursive_and_static_mutex](../6c_recursive_and_static_mutex/README.md)
