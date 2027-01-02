# Lab 6b — Mutex Holder & Priority Inheritance

Inspects mutex ownership with `xSemaphoreGetMutexHolder()` and shows **priority inheritance**: when a priority-`3` task blocks on a mutex held by a priority-`1` task, FreeRTOS temporarily boosts the holder's priority to `3` so it finishes and unlocks quickly.

## Concept Explanation *(from Study Guide — Concept 6b: Mutexes, Part 2)*
- `xSemaphoreGetMutexHolder(mutex)` returns the `TaskHandle_t` of the task holding the mutex (or `NULL` if unlocked).
- **Priority inheritance** prevents *priority inversion*: a waiting high-priority task lends its priority to the lower-priority mutex holder until `xSemaphoreGive()` is called, then the holder's original priority is restored automatically.

## Predict
Before uploading, answer:
1. When `vLowTask` (base priority `1`) holds `lockMutex` and `vHighTask` (priority `3`) blocks waiting for it, what priority does `uxTaskPriorityGet(NULL)` report inside `vLowTask`?
2. What priority does `vLowTask` return to right after calling `xSemaphoreGive(lockMutex)`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Low took mutex; prio before High waits = 1
  Holder matches Low? YES
  Low prio while High waits (boosted!) = 3
  >>> High acquired mutex!
  Low prio after Give (restored)       = 1
  ```
  *(Right after `xSemaphoreGive()`, `vHighTask` (priority `3`) preempts `vLowTask` on Core `1`, so `>>> High acquired mutex!` prints before `Low prio after Give`.)*

## Why
- Both tasks are pinned to **Core 1**. `vHighTask` (priority `3`) waits on the binary semaphore `startHighSem` with no timed delays.
- Each cycle, `vLowTask` (base priority `1`) takes `lockMutex`, prints its initial priority (`1`) and owner check (`YES`), and calls `xSemaphoreGive(startHighSem)`.
- `vHighTask` immediately preempts `vLowTask` inside `xSemaphoreGive(startHighSem)`, calls `xSemaphoreTake(lockMutex, portMAX_DELAY)`, and **blocks on `lockMutex` on every cycle**. Because `lockMutex` was created with `xSemaphoreCreateMutex()` (not `xSemaphoreCreateBinary()`), the kernel tracks its owner (`holder == lowHandle`) and automatically boosts `vLowTask` to priority `3` before returning control to it.
- When `vLowTask` releases `lockMutex`, its priority is restored to `1`, `vHighTask` preempts immediately to acquire/release `lockMutex` and block on `startHighSem` again, and `vLowTask` prints its restored priority (`1`) before delaying `2000 ms`.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `xSemaphoreCreateMutex()` with `xSemaphoreCreateBinary()` (and call `xSemaphoreGive(lockMutex)` once in `setup()`):**
   - *Predicted result:* `vLowTask` is **not** boosted to priority `3` (binary semaphores have no ownership or priority inheritance), and `xSemaphoreGetMutexHolder()` returns `NULL`.

## Practice
Try the matching exercises in **[practice_questions/06_mutexes/PRACTICE.md](../../practice_questions/06_mutexes/PRACTICE.md)**.

- **Next →** [1c_pinned_core_and_stack_watermark](../../03_advanced/1c_pinned_core_and_stack_watermark/README.md) — start Advanced!
