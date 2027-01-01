# Concept 5 — Semaphores (`5a → 5b → 5c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`5a`) → Intermediate (`5b`) → Advanced (`5c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 5a — Basic: Binary Signaling & Token Collapse

### Signal from a Task
- **Goal:** `vGiverTask` signals every `1000 ms`; `vTakerTask` blocks with `portMAX_DELAY` and prints `"Signal received!"`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"Signal received!"` prints once every second.
- **Hint:** Check `syncSem == NULL` before creating tasks and `xSemaphoreTake(...) == pdTRUE`.
- **Why question:** Does `xSemaphoreCreateBinary()` start empty (`0`) or full (`1`)?
- **Solution:** [`solutions/01_signal_from_task/01_signal_from_task.ino`](solutions/01_signal_from_task/01_signal_from_task.ino)

### Signal from a Button
- **Goal:** Poll `GPIO 16` (`INPUT_PULLDOWN`) every `50 ms`, give on rising edge; `vLedTask` blinks `GPIO 4` once per press.
- **Wiring:** Pushbutton on `GPIO 16` → `3.3V`; LED + resistor on `GPIO 4` → `GND`.
- **Expected behavior *(not tested on hardware)*:** One `200 ms` blink and `"Blink triggered!"` per press *(real buttons may bounce)*.
- **Hint:** Detect rising edge with `prevPressed`.
- **Why question:** Why is a binary semaphore enough here instead of a queue?
- **Solution:** [`solutions/02_signal_from_button/02_signal_from_button.ino`](solutions/02_signal_from_button/02_signal_from_button.ino)

### Two Signals, Two Tasks
- **Goal:** Use `semFast` (`600 ms`) and `semSlow` (`1800 ms`) to wake two dedicated handler tasks.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"FAST event"` prints about `3` times per `"SLOW event"`.
- **Hint:** Create and `NULL`-check both semaphores before creating tasks.
- **Why question:** Why does `vSlowHandler` consume `0%` CPU between signals?
- **Solution:** [`solutions/03_two_signals_two_tasks/03_two_signals_two_tasks.ino`](solutions/03_two_signals_two_tasks/03_two_signals_two_tasks.ino)

### Repeated Gives Collapse into One
- **Goal:** Pin both tasks to **Core 1** with `vGiverTask` (prio `2`) > `vTakerTask` (prio `1`). `Giver` calls `xSemaphoreGive()` `3` times in a row every `2500 ms`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** All `3` gives finish before `Taker` runs, and `Taker` prints `"Taker woke up!"` **only once** per burst.
- **Hint:** Use `xTaskCreatePinnedToCore(..., 1)` (`Giver` prio `2`, `Taker` prio `1`).
- **Why question:** Why do we pin both tasks to Core `1` with `Giver` higher priority — and which primitive counts all `3` events?
- **Solution:** [`solutions/04_repeated_gives_collapse/04_repeated_gives_collapse.ino`](solutions/04_repeated_gives_collapse/04_repeated_gives_collapse.ino)

---

## 5b — Intermediate: Timed Take & Count Inspection

### Detect Timeouts & Inspect Count
- **Goal:** `vGiver` gives every `1800 ms`; `vTaker` waits up to `600 ms` and prints `"Timeout"` if nothing arrives, plus `uxSemaphoreGetCount()` on both sides.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `Timeout (600 ms elapsed)` between gives *(on unpinned cores, `After Give` may show `0` if `Taker` takes first)*.
- **Hint:** Pass `pdMS_TO_TICKS(600)` as the second argument of `xSemaphoreTake()`.
- **Why question:** Why must you check `xSemaphoreTake() == pdTRUE` when using a finite timeout?
- **Solution:** [`solutions/05_timed_take_and_count/05_timed_take_and_count.ino`](solutions/05_timed_take_and_count/05_timed_take_and_count.ino)

---

## 5c — Advanced: Counting Semaphore for Bursts

### Preserve All 3 Burst Events
- **Goal:** Replace the binary semaphore from `5a` Level 4 with `xSemaphoreCreateCounting(5, 0)` on Core `1` (`Giver` prio `2` > `Taker` prio `1`).
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Burst give` prints counts `1`, `2`, `3`; then `vSlowTaker` handles **all 3** events (`remaining = 2`, `1`, `0`).
- **Hint:** Pass `(5, 0)` to `xSemaphoreCreateCounting(maxCount, initialCount)`.
- **Why question:** How does `xSemaphoreCreateCounting(5, 0)` behave differently from `xSemaphoreCreateBinary()` during a burst?
- **Solution:** [`solutions/06_counting_burst_events/06_counting_burst_events.ino`](solutions/06_counting_burst_events/06_counting_burst_events.ino)
