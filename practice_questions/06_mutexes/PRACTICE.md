# Concept 6 — Mutexes (`6a → 6b → 6c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`6a`) → Intermediate (`6b`) → Advanced (`6c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 6a — Basic: Ownership Locks & Shared Data

### Mixed-Up Serial Lines (No Mutex)
- **Goal:** Pin two tasks to Core `0` and Core `1`, each printing a multi-part line without a mutex.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Multi-part lines can interleave/mix mid-line across both cores.
- **Hint:** Split each line across several `Serial.print()` calls.
- **Why question:** Why does splitting one sentence into 4 `Serial.print()` calls break without a lock on dual-core ESP32?
- **Solution:** [`solutions/01_mixed_serial_lines/01_mixed_serial_lines.ino`](solutions/01_mixed_serial_lines/01_mixed_serial_lines.ino)

### Fix Serial Lines with a Mutex
- **Goal:** Wrap the multi-part `Serial.print()` calls inside `xSemaphoreTake(serialMutex, portMAX_DELAY)` / `xSemaphoreGive(serialMutex)`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line prints cleanly and completely with no mixed fragments.
- **Hint:** Create and `NULL`-check `serialMutex` in `setup()`.
- **Why question:** Why must the task that calls `xSemaphoreTake()` on a mutex be the **same** task that calls `xSemaphoreGive()`?
- **Solution:** [`solutions/02_fix_serial_with_mutex/02_fix_serial_with_mutex.ino`](solutions/02_fix_serial_with_mutex/02_fix_serial_with_mutex.ino)

### Protect a Shared Counter (Copy Before Print)
- **Goal:** Pin `vWorker0` (Core `0`) and `vWorker1` (Core `1`) sharing `uint32_t sharedCount`. Increment and copy under `dataMutex`, **unlock**, then print with one `Serial.printf()` call.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every number (`1, 2, 3, ...`) appears **exactly once** with no lost or duplicated increments, **but lines may appear out of order** (e.g., `2` before `1`) because printing happens after unlocking.
- **Hint:** Call `Serial.printf("%s -> %lu\n", label, (unsigned long)localCopy);` **after** `xSemaphoreGive(dataMutex)`.
- **Why question:** Why is copying `sharedCount` and calling `Serial.printf()` *after* unlocking better than holding the mutex — and why can lines still appear out of order?
- **Solution:** [`solutions/03_protect_shared_counter/03_protect_shared_counter.ino`](solutions/03_protect_shared_counter/03_protect_shared_counter.ino)

### Protect Two Related Values Together
- **Goal:** Keep `sharedTemp` and `sharedHum` (`hum == temp * 2`) updated together under one `dataMutex` lock on Core `0`, and copied together under the same lock on Core `1`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every printed pair satisfies `hum == temp * 2`.
- **Hint:** Lock once around **both** writes in the writer, and once around **both** reads in the reader.
- **Why question:** What bug could happen if the writer locked separately around `sharedTemp` and `sharedHum`?
- **Solution:** [`solutions/04_protect_two_related_values/04_protect_two_related_values.ino`](solutions/04_protect_two_related_values/04_protect_two_related_values.ino)

---

## 6b — Intermediate: Holder Check & Priority Inheritance

### Verify Ownership & Priority Boost
- **Goal:** Pin `vLow` (prio `1`) and `vHigh` (prio `3`) to Core `1`. Have `vHigh` wait on a binary semaphore (`startHighSem`, with no timed delays). On every cycle, `vLow` takes `lockM`, prints its initial priority (`1`) and `xSemaphoreGetMutexHolder(lockM) == lowH`, gives `startHighSem` so `vHigh` preempts and blocks on `lockM`, then prints its boosted priority (`3`), unlocks, and prints its restored priority (`1`).
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Low prio initial = 1`, `holder==Low: YES`, `Low prio boosted = 3`, `High got mutex!`, then `Low prio restored = 1` on every cycle.
- **Hint:** Create `startHighSem` with `xSemaphoreCreateBinary()`, create `vHigh` first on Core `1` so it blocks on `startHighSem`, and remove all `vTaskDelay()` calls from `vHigh`.
- **Why question:** Why does priority inheritance help prevent *priority inversion* — and why is a binary semaphore handshake more reliable than timed delays here?
- **Solution:** [`solutions/05_holder_and_inheritance/05_holder_and_inheritance.ino`](solutions/05_holder_and_inheritance/05_holder_and_inheritance.ino)

---

## 6c — Advanced: Recursive & Static Mutex

### Nested Locking Without Self-Deadlock
- **Goal:** Lock a recursive mutex (`recM`) inside `vDemo`, call `stepTwo()` which locks it again, and unlock both times. Also test a zero-heap static mutex (`xSemaphoreCreateMutexStatic`).
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints depth `1`, depth `2`, and `staticM ok (0 heap bytes)`.
- **Hint:** Match every `xSemaphoreTakeRecursive()` with an `xSemaphoreGiveRecursive()`.
- **Why question:** What happens if you try to lock a **normal** mutex twice from the same task?
- **Solution:** [`solutions/06_recursive_static_mutex/06_recursive_static_mutex.ino`](solutions/06_recursive_static_mutex/06_recursive_static_mutex.ino)
