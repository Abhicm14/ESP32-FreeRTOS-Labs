# Lab 6a Bonus Demo — Dual-Core Race Condition (With vs Without Mutex)

Shows **why** a mutex is required when two tasks pinned to **different cores** (`Core 0` and `Core 1`) each increment a shared `volatile` counter **`100,000` times**.

## Concept Explanation *(from Study Guide — Concept 6a: Why Mutexes Matter on Dual-Core, Part 1)*
- A statement like `counter = counter + 1` is **three separate steps**: **read → add 1 → write back**.
- On a dual-core ESP32, **Core 0** and **Core 1** can execute those steps at the exact same instant and overwrite each other's result — silently losing counts.
- `volatile` stops the compiler from caching a variable in a register, but it **never** makes read-modify-write atomic across cores. Only a **mutex** (`xSemaphoreTake` / `xSemaphoreGive`) forces one core inside the critical section at a time.

## Problem
`6a_mutexes.ino` shows a mutex *working*, not what breaks when you forget it. How do you prove that overlapping read-modify-write steps lose counts on a dual-core ESP32?

## Predict
Before uploading, answer:
1. Two tasks each add `1` to `unsafeCounter` `100,000` times without a lock. Is the result always `200,000`?
2. Why does the sketch wait on `doneSem` **twice** before printing each total?
3. What total should `safeCounter` reach when protected by `counterMutex`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3`. Across 5 runs, `WITHOUT mutex` gave **`101118` to `101184`** (may differ on other boards); `WITH mutex` gave **`200000`** every run.
- **Serial Monitor:** `115200` baud.
- **Expected output *(passed on hardware; observed `WITHOUT mutex` range `101118–101184` across 5 runs on `ESP32-D0WD-V3`)*:**
  ```text
  Dual-Core Mutex Race Demo (Core 0 + Core 1)
  Expected total: 200000
  WITHOUT mutex total: <typically less than 200000, varies per run>
  WITH mutex total:    200000
  ```
  *(Runs once at boot. Press **EN / RESET** to run again and watch the `WITHOUT mutex` number change.)*

## Why
- `counter = counter + 1` is **not** a single atomic step — it is three steps: **read → add 1 → write back**.
- Because one task is pinned to **Core 0** and the other to **Core 1** (`2048`-**byte** stacks), both can read the same value at the same time, both add `1`, and both write back — **losing one increment**.
- `volatile` tells the compiler not to cache the variable in a register, but it does **not** make read-modify-write atomic.
- Wrapping the increment in `xSemaphoreTake(counterMutex, portMAX_DELAY)` / `xSemaphoreGive(counterMutex)` forces only one core inside the critical section at a time, guaranteeing `200,000`.
- `doneSem` (a counting semaphore, max `2`, initial `0`) ensures `setup()` waits until **both** tasks finish before printing.

## Break it
*(Result below is predicted, **not yet tested on hardware**.)*
1. **Pin both unsafe tasks to Core 1** (`core = 1` for both):
   - *Predicted result:* Lost counts happen much less often (or may hit `200,000` on some runs) because the two cores are no longer executing `unsafeCounter = unsafeCounter + 1` at the exact same instant — proving why dual-core pinning makes the race dramatically more visible.

## Practice
Try the matching exercises in **[practice_questions/06_mutexes/PRACTICE.md](../../../practice_questions/06_mutexes/PRACTICE.md)**.

- **Next →** [02_intermediate/1b_task_parameters](../../../02_intermediate/1b_task_parameters/README.md) — start Intermediate!
