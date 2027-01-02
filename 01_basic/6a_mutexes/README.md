# Lab 6a — Mutexes (Protecting Shared Data)

Uses a FreeRTOS **mutex** so two competing tasks (`Worker 1` and `Worker 2`) can safely increment and print a shared counter.

## Concept Explanation *(from Study Guide — Concept 6a: Mutexes, Part 1)*
- A **mutex** (*mutual exclusion*) is an **ownership lock** — only one task can hold it at a time.
- Use a mutex to protect **shared data** (such as a counter or sensor reading pair). A binary semaphore is unsafe for ownership locks because it has no owner or priority inheritance.

**Block 1 — Handle variable:** `SemaphoreHandle_t name;` (same handle type as semaphores, different object and rules).  
**Block 2 — Create:** `name = xSemaphoreCreateMutex();` (check `!= NULL` before creating tasks).  
**Block 3 — Lock / unlock:**
```cpp
if (xSemaphoreTake(name, ticksToWait) == pdTRUE) {
  // short critical section on shared data
  xSemaphoreGive(name); // ONLY the owner unlocks!
}
```

## Problem
When two tasks both read, modify, and write the same global variable (`sharedCounter++`), their steps can overlap — especially across the ESP32's **two cores** — losing increments. How do you guarantee only one task touches `sharedCounter` at a time?

> **Want to see the failure first?** Run the standalone dual-core race demo in [`6a_mutex_race_demo/`](6a_mutex_race_demo/README.md) — two tasks on Cores 0 and 1 each increment a counter `100,000` times with and without a mutex!

## Predict
Before uploading, answer:
1. Why does `6a_mutexes.ino` check `xSemaphoreTake(...) == pdTRUE` before updating `sharedCounter`?
2. Should `Worker 2` ever call `xSemaphoreGive(resourceMutex)` if `Worker 1` locked it?
3. What sequence of numbers should appear on Serial?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not yet tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not yet tested on hardware)*:**
  ```text
  Mutex is Created Successfully
  1
  2
  3
  4
  ```
  *(Increments sequentially with no skipped or repeated numbers — two updates per `~500 ms` cycle.)*

## Why
- `xSemaphoreCreateMutex()` creates an ownership lock with **priority inheritance**, checked for `NULL` before creating tasks (each with a `2048`-**byte** stack).
- Only one task can hold `resourceMutex` at a time. The task that calls `Take()` **must** be the task that calls `Give()`.
- Checking `== pdTRUE` ensures a task never writes to `sharedCounter` or calls `Give()` if its `2000 ms` wait timed out.
- *Tip:* In larger projects, keep critical sections as short as possible — avoid slow `Serial.print()` calls inside a mutex when you can copy the value first and print after `Give()`.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Run `6a_mutex_race_demo/`** (two tasks on Core 0 and Core 1, `100,000` increments each, no lock):
   - *Predicted result:* Without a mutex, the final count is typically **less than `200,000`** because of overlapping read-modify-write steps across the two cores. With a mutex, the final count is **`200,000`**.
2. **Delete `xSemaphoreGive(resourceMutex)` after `Serial.println(sharedCounter)`:**
   - *Predicted result:* The mutex stays locked forever, so the next `Take()` times out after `2000 ms` and counting stops at `1`.

- **You finished the main beginner path!**

*Optional, for later:* [6a_mutex_race_demo](6a_mutex_race_demo/README.md) (see lost counts without a mutex) or [02_intermediate/1b_task_parameters](../../02_intermediate/1b_task_parameters/README.md).

## Practice
Try the matching exercises (with solutions) in **[practice_questions/06_mutexes/PRACTICE.md](../../practice_questions/06_mutexes/PRACTICE.md)**.
