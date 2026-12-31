# Lab 6a Bonus Demo — Dual-Core Race Condition (With vs Without Mutex)

Shows **why** a mutex is required when two tasks pinned to **different cores** (`Core 0` and `Core 1`) each increment a shared `volatile` counter **`100,000` times**.

## Problem
`6a_mutexes.ino` shows a mutex *working*, not what breaks when you forget it. How do you prove that overlapping read-modify-write steps lose counts on a dual-core ESP32?

## Predict
Before uploading, answer:
1. Two tasks each add `1` to `unsafeCounter` `100,000` times without a lock. Is the result always `200,000`?
2. Why does the sketch wait on `doneSem` **twice** before printing each total?
3. What total should `safeCounter` reach when protected by `counterMutex`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not yet tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not yet tested on hardware)*:**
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
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Pin both unsafe tasks to Core 1** (`core = 1` for both):
   - *Predicted result:* Lost counts happen much less often (or may hit `200,000` on some runs) because the two cores are no longer executing `unsafeCounter = unsafeCounter + 1` at the exact same instant — proving why dual-core pinning makes the race dramatically more visible.
2. **Raise `INCREMENTS_PER_TASK` to `5000000` without yielding:**
   - *Predicted result:* Taking the CPU continuously on Core 0 for several seconds can trigger the Task Watchdog Timer (TWDT) reset.
