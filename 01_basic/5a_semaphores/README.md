# Lab 5a — Binary Semaphores

Synchronizes a **Giver** task and a **Taker** task using a binary semaphore (event signaling with no data payload).

## Concept Explanation *(from Study Guide — Concept 5a: Semaphores, Part 1)*
- A **binary semaphore** carries **no data** — it is a **signal only** (like a bell or a `0`/`1` token).
- One task gives the token; another task waits for it.

**Block 1 — Handle variable:** `SemaphoreHandle_t name;` (global ID card shared by giver and taker).  
**Block 2 — Create:** `name = xSemaphoreCreateBinary();` (starts **empty = `0`**; check `!= NULL`).  
**Block 3 — Give:** `xSemaphoreGive(name);` (sets token `0 → 1`, waking a blocked waiter instantly).  
**Block 4 — Take:** `xSemaphoreTake(name, ticksToWait);` (`pdTRUE` = taken, `pdFALSE` = timeout; no `&` because no data is copied).

## Problem
Sometimes one task only needs to tell another task *"an event happened — run now"*, without sending any number or struct. How do you wake a waiting task with zero polling?

## Predict
Before uploading, answer:
1. Does `xSemaphoreCreateBinary()` start empty (`0`) or full (`1`)?
2. Looking at `5a_semaphores.ino`, what prints **after** `Semaphore Created Successfully`?
3. If `vGiverTask` calls `xSemaphoreGive()` twice quickly before `vTakerTask` runs, how many times does `Event signaled` print?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3`.
- **Serial Monitor:** `115200` baud.
- **Expected output *(passed on hardware)*:**
  ```text
  Semaphore Created Successfully
  Event signaled
  Event signaled
  Event signaled
  ```
  *(`Event signaled` repeats every `1 s`.)*

## Why
- `xSemaphoreCreateBinary()` creates a 0/1 token that starts **empty** (`0`), checked for `NULL` before creating tasks (each with a `2048`-**byte** stack).
- `vTakerTask` blocks inside `xSemaphoreTake(syncSem, portMAX_DELAY)` using 0% CPU until signaled.
- Every `1 s`, `vGiverTask` calls `xSemaphoreGive(syncSem)`, waking `vTakerTask` to print `"Event signaled"`.
- Unlike a queue, a binary semaphore carries **no data** and does not count multiple back-to-back events.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Call `xSemaphoreGive(syncSem)` twice in a row before `vTaskDelay(1000)`** (while `vTakerTask` sleeps `2000 ms` per loop):
   - *Predicted result:* Only **one** token is held (`0` or `1`); extra gives are lost until taken (a counting semaphore or queue is needed to count events).
2. **Use `syncSem` before checking `syncSem == NULL` on a failed create:**
   - *Predicted result:* Dereferencing a `NULL` semaphore handle crashes/aborts the ESP32.

- **Next →** [6a_mutexes](../6a_mutexes/README.md)

## Practice
Try the 4 progressive exercises (with solutions) in **[practice_questions/5a_semaphores/PRACTICE.md](../../practice_questions/5a_semaphores/PRACTICE.md)**.
