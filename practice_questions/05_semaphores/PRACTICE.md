# Lab 5a — Practice Exercises (4 Levels)

Four short exercises using **only concepts taught up to Lab 5a**: `xTaskCreate()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `xSemaphoreCreateBinary()`, `xSemaphoreGive()`, `xSemaphoreTake()`, and `portMAX_DELAY`.

> **Hardware Status:** All 4 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Signal from a Task
- **Goal:** Create a binary semaphore. `vGiverTask` signals every `1000 ms`; `vTakerTask` blocks with `portMAX_DELAY` and prints `"Signal received!"`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"Signal received!"` prints once every second.
- **Hint:** Check `if (syncSem == NULL)` before creating the tasks, and check `if (xSemaphoreTake(syncSem, portMAX_DELAY) == pdTRUE)`.
- **Why question:** Does `xSemaphoreCreateBinary()` start empty (`0`) or full (`1`) — and what happens if `vTakerTask` starts before `vGiverTask` calls `Give()`?
- **Solution:** [`solutions/01_signal_from_task/01_signal_from_task.ino`](solutions/01_signal_from_task/01_signal_from_task.ino)

---

## Level 2 — Signal from a Button
- **Goal:** Poll a pushbutton on `GPIO 16` (`INPUT_PULLDOWN`) every `50 ms`. On a rising edge, call `xSemaphoreGive(buttonSem)`. A separate `vLedTask` blocks on `buttonSem` and blinks an LED on `GPIO 4` once per signal.
- **Wiring:** Pushbutton on `GPIO 16` → `3.3V` (`INPUT_PULLDOWN`); LED + resistor on `GPIO 4` → `GND`.
- **Expected behavior *(not tested on hardware)*:** LED stays OFF while idle. Pressing the button triggers a single `200 ms` blink and prints `"Blink triggered!"` *(real buttons may bounce slightly without debounce)*.
- **Hint:** Detect rising edge using `bool prevPressed = false;` and `if (pressed && !prevPressed)`.
- **Why question:** Why is a binary semaphore enough here instead of a queue?
- **Solution:** [`solutions/02_signal_from_button/02_signal_from_button.ino`](solutions/02_signal_from_button/02_signal_from_button.ino)

---

## Level 3 — Two Signals, Two Tasks
- **Goal:** Create two separate binary semaphores (`semFast`, `semSlow`). One `vTimerGiver` task signals `semFast` every `600 ms` and `semSlow` every `1800 ms`; two separate taker tasks wait on their own semaphore.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"FAST event"` prints about `3` times for every `"SLOW event"`.
- **Hint:** Create and `NULL`-check both `semFast` and `semSlow` before calling `xTaskCreate()`.
- **Why question:** Why does `vSlowHandler` consume `0%` CPU during the `1800 ms` between signals?
- **Solution:** [`solutions/03_two_signals_two_tasks/03_two_signals_two_tasks.ino`](solutions/03_two_signals_two_tasks/03_two_signals_two_tasks.ino)

---

## Level 4 — Repeated Gives Collapse into One
- **Goal:** Pin both tasks to **Core 1** with **`vGiverTask` at priority `2`** and **`vTakerTask` at priority `1`**. `vGiverTask` calls `xSemaphoreGive(syncSem)` **3 times in a row** every `2500 ms` (printing each give), while `vTakerTask` waits with `portMAX_DELAY` and sleeps `2000 ms` after each wake.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Because both tasks share Core `1` and `Giver` has higher priority (`2 > 1`), all `3` gives (`Give 1`, `Give 2`, `Give 3`) finish before `Taker` runs — and `vTakerTask` prints `"Taker woke up!"` **only once** per burst, proving a binary semaphore stores at most **1** token!
- **Hint:** Use `xTaskCreatePinnedToCore(..., 1)` for both tasks (`Giver` priority `2`, `Taker` priority `1`), and call `xSemaphoreGive(syncSem)` inside a `for (int i = 1; i <= 3; i++)` loop with no delay between gives.
- **Why question:** Why do we pin both tasks to Core `1` with `Giver` at a higher priority here — and which primitive would you use if you needed to count all `3` events?
- **Solution:** [`solutions/04_repeated_gives_collapse/04_repeated_gives_collapse.ino`](solutions/04_repeated_gives_collapse/04_repeated_gives_collapse.ino)
