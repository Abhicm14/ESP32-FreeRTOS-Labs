# Lab 6a — Practice Exercises (4 Levels)

Four short exercises using **only concepts taught up to Lab 6a**: `xTaskCreatePinnedToCore()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `xSemaphoreCreateMutex()`, `xSemaphoreTake()`, `xSemaphoreGive()`, and `portMAX_DELAY`.

> **Hardware Status:** All 4 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Mixed-Up Serial Lines (No Mutex)
- **Goal:** Pin two tasks to **Core 0** and **Core 1**. Each prints a multi-part line (`"Task A: [1] [2] [3]\n"` and `"Task B: <1> <2> <3>\n"`) using separate `Serial.print()` calls **without** any mutex.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Because both cores call `Serial.print()` concurrently without a lock, output lines can interleave/mix mid-line (e.g., `Task A: [1] Task B: <1> [2] [3]`).
- **Hint:** Split each line across several `Serial.print()` calls so the two cores can overlap right between characters.
- **Why question:** Why does printing a single sentence with 4 `Serial.print()` calls break without a lock on a dual-core ESP32?
- **Solution:** [`solutions/01_mixed_serial_lines/01_mixed_serial_lines.ino`](solutions/01_mixed_serial_lines/01_mixed_serial_lines.ino)

---

## Level 2 — Fix Serial Lines with a Mutex
- **Goal:** Take Level 1 and wrap the multi-part `Serial.print()` block inside `xSemaphoreTake(serialMutex, portMAX_DELAY)` / `xSemaphoreGive(serialMutex)` (checking `== pdTRUE`).
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line prints cleanly and completely — no mixed fragments between `Task A` and `Task B`.
- **Hint:** Create and `NULL`-check `serialMutex = xSemaphoreCreateMutex();` in `setup()` before creating either task.
- **Why question:** Why must the task that calls `xSemaphoreTake(serialMutex, ...)` be the **same** task that calls `xSemaphoreGive(serialMutex)`?
- **Solution:** [`solutions/02_fix_serial_with_mutex/02_fix_serial_with_mutex.ino`](solutions/02_fix_serial_with_mutex/02_fix_serial_with_mutex.ino)

---

## Level 3 — Protect a Shared Counter (Copy Before Print)
- **Goal:** Pin `vWorker0` (Core `0`) and `vWorker1` (Core `1`) sharing one global `uint32_t sharedCount = 0;`. Each increments `sharedCount` inside `dataMutex`, copies the new value to a local variable, **unlocks**, and *then* prints the line using a single `Serial.printf()` call.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every number (`1, 2, 3, ...`) appears **exactly once** with no lost or duplicated increments, **but lines may appear out of order** (e.g., `2` before `1`) because printing happens after unlocking.
- **Hint:** Keep the critical section as short as possible — call `Serial.printf("%s -> %lu\n", label, (unsigned long)localCopy);` **after** `xSemaphoreGive(dataMutex)`.
- **Why question:** Why is copying `sharedCount` into a local variable and calling `Serial.printf()` *after* unlocking better than holding the mutex during printing — and why can lines still appear out of order?
- **Solution:** [`solutions/03_protect_shared_counter/03_protect_shared_counter.ino`](solutions/03_protect_shared_counter/03_protect_shared_counter.ino)

---

## Level 4 — Protect Two Related Values Together
- **Goal:** Keep a temperature/humidity **pair** (`float sharedTemp`, `float sharedHum`) where `vWriterTask` (Core `0`) updates both values together under `dataMutex` (`20.0 / 40.0`, `21.0 / 42.0`, `22.0 / 44.0`, ... — always `hum = temp * 2`). `vReaderTask` (Core `1`) copies both values under the **same** lock, unlocks, and prints the pair.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every printed pair stays consistent (`hum == temp * 2` on every line) — never a mismatched pair like `temp=21.0, hum=40.0`.
- **Hint:** Lock `dataMutex` once in the writer around **both** assignments, and lock once in the reader around **both** local copies.
- **Why question:** What bug could happen if the writer locked `dataMutex` around `sharedTemp`, unlocked, and then locked again around `sharedHum`?
- **Solution:** [`solutions/04_protect_two_related_values/04_protect_two_related_values.ino`](solutions/04_protect_two_related_values/04_protect_two_related_values.ino)
