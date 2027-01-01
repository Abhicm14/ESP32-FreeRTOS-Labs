# Lab 6c — Recursive & Static Mutex

Demonstrates a **recursive mutex** (same task safely locking twice via nested helper functions), a **static mutex** (zero heap allocation), and deleting a heap mutex with `vSemaphoreDelete()`.

## Concept Explanation *(from Study Guide — Concept 6c: Mutexes, Part 3)*
- A **normal mutex** deadlocks if the *same* task tries to take it twice without giving first.
- A **recursive mutex** tracks a lock count — the owner may call `xSemaphoreTakeRecursive()` multiple times, and **must** match it with the exact same number of `xSemaphoreGiveRecursive()` calls.
- **`xSemaphoreCreateMutexStatic(&buf)`** avoids heap fragmentation by using caller-supplied static RAM.
- **`vSemaphoreDelete(m)`** frees a heap-allocated mutex once no task uses it.

## Predict
Before uploading, answer:
1. Why does `innerHelper()` succeed in locking `recMutex` even though `vDemoTask` already holds it?
2. How many `xSemaphoreGiveRecursive()` calls are needed to fully release `recMutex`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  outer locked (depth 1) temp=27.5
    inner locked (depth 2) hum=55.0
  staticMutex locked and unlocked (0 heap bytes).
  recMutex deleted; demo complete (idling).
  ```

## Why
- Nested helper calls often happen in driver layers. A recursive mutex prevents self-deadlock while preserving single-owner protection across tasks.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `xSemaphoreCreateRecursiveMutex()` / `TakeRecursive` / `GiveRecursive` with a normal `xSemaphoreCreateMutex()` / `Take` / `Give`:**
   - *Predicted result:* `vDemoTask` deadlocks permanently inside `innerHelper()` waiting for itself to release the mutex!

## Practice
Try the matching exercises in **[practice_questions/06_mutexes/PRACTICE.md](../../practice_questions/06_mutexes/PRACTICE.md)**.

- **Next →** [04_interrupts_and_timers/01_software_timers](../../04_interrupts_and_timers/01_software_timers/README.md)
