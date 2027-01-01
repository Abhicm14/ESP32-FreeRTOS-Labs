# Lab 3b — Task Priority Get & Set

Reads a task's current priority with `uxTaskPriorityGet()` and raises it at runtime using `vTaskPrioritySet()`.

## Concept Explanation *(from Study Guide — Concept 3b: Priorities & Preemption, Part 2)*
- Priorities do not have to stay fixed forever after `xTaskCreate()`.
- `xTaskGetCurrentTaskHandle()` returns your **own** `TaskHandle_t`.
- `uxTaskPriorityGet(handle)` reads a task's priority (`NULL` = self).
- `vTaskPrioritySet(handle, newPrio)` changes a task's priority at runtime (handle passed by value — no `&`).

## Predict
Before uploading, answer:
1. When `vControllerTask` raises `workerHandle` from priority `1` to `2` on Core `1`, what number will `vWorkerTask` print on its next loop?
2. After the first `3 s`, does `vControllerTask` keep raising the priority again?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Priority = 1
  Priority Raised to = 2
  Priority = 2
  Priority = 2
  ```

## Why
- `vWorkerTask` saves its handle into `workerHandle` during creation (`&workerHandle` as arg 6).
- On its first run, `vControllerTask` reads `uxTaskPriorityGet(workerHandle)` (`1 < 2`), calls `vTaskPrioritySet(workerHandle, 2)`, and prints the updated priority. On later cycles `now` is already `2`, so the `if (now < 2)` block is skipped.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `vTaskPrioritySet(workerHandle, 2);` to toggle between `1` and `3` every `3 s`:**
   - *Predicted result:* `vWorkerTask` alternates printing `Priority = 1` and `Priority = 3`.
2. **Pass `NULL` instead of `workerHandle` to `vTaskPrioritySet(NULL, 2)`:**
   - *Predicted result:* `vControllerTask` raises **its own** priority instead of `vWorkerTask`'s, so `vWorkerTask` stays at `1`.

## Practice
Try the matching exercises in **[practice_questions/03_priorities/PRACTICE.md](../../practice_questions/03_priorities/PRACTICE.md)**.

- **Next →** [4b_queue_peek_and_waiting](../4b_queue_peek_and_waiting/README.md)
