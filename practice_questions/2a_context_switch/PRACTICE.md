# Lab 2a — Practice Exercises (4 Levels)

Four short exercises using **only concepts taught up to Lab 2a**: `xTaskCreate()`, `xTaskCreatePinnedToCore()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `xPortGetCoreID()`, and private stack variables.

> **Hardware Status:** All 4 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Two Private Counters on Core 1
- **Goal:** Run two tasks pinned to **Core 1** (`vTaskA` every `300 ms`, `vTaskB` every `700 ms`), each incrementing its own local counter starting at `0`.
- **Wiring:** Standalone ESP32-DevKitC (no external wiring — Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Task A` increments roughly twice as often as `Task B` (`A: 1`, `A: 2`, `B: 1`, ...). Neither counter resets when the other task runs. Print order on shared ticks (`0 ms`, `2100 ms`) is not guaranteed.
- **Hint:** Declare `int countA = 0;` inside `vTaskA` and `int countB = 0;` inside `vTaskB` (not as globals), and pin both tasks to Core `1` with `xTaskCreatePinnedToCore(..., 1)`.
- **Why question:** Why does `countA` keep its previous value after `Task B` takes the CPU?
- **Solution:** [`solutions/01_two_counters_core1/01_two_counters_core1.ino`](solutions/01_two_counters_core1/01_two_counters_core1.ino)

---

## Level 2 — Prove Both Tasks Share Core 1
- **Goal:** Extend Level 1 so both `vTaskA` and `vTaskB` also print `xPortGetCoreID()` on every line.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line from both `Task A` and `Task B` reports `Core 1` (e.g., `Task A [Core 1]: 1`, `Task B [Core 1]: 1`).
- **Hint:** Call `xPortGetCoreID()` inside each task loop and print the returned number (`0` or `1`).
- **Why question:** Why do we need to prove both tasks run on Core `1` when demonstrating a context switch?
- **Solution:** [`solutions/02_two_counters_with_core_id/02_two_counters_with_core_id.ino`](solutions/02_two_counters_with_core_id/02_two_counters_with_core_id.ino)

---

## Level 3 — Three Tasks with Private Counters on One Core
- **Goal:** Run **three** tasks pinned to **Core 1** with different periods (`Fast`: `200 ms`, `Medium`: `500 ms`, `Slow`: `1000 ms`), each keeping its own local counter and printing its core ID.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line reports `Core 1`. Roughly `5` `Fast` lines and `2` `Medium` lines appear per `1` `Slow` line, and all three counters climb independently.
- **Hint:** Call `xTaskCreatePinnedToCore(..., 2048, NULL, 1, NULL, 1)` three times — once for each task function — all at priority `1` on Core `1`.
- **Why question:** Does adding a third equal-priority task require you to write any manual switching code? Why or why not?
- **Solution:** [`solutions/03_three_tasks_core1/03_three_tasks_core1.ino`](solutions/03_three_tasks_core1/03_three_tasks_core1.ino)

---

## Level 4 — Unpinned vs Pinned (Three Tasks)
- **Goal:** Keep `Task A` and `Task B` pinned to **Core 1**, and create `Task C` **unpinned** with `xTaskCreate()`. Print each task's counter and `xPortGetCoreID()`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware — `Task C` core may vary per run/board)*:** `Task A` and `Task B` always print `Core 1`. `Task C` prints either `Core 0` or `Core 1`, chosen by the scheduler.
- **Hint:** Use `xTaskCreatePinnedToCore(..., 1)` for `Task A` and `Task B`, and `xTaskCreate(...)` (no core argument) for `Task C`.
- **Why question:** If `Task C` lands on `Core 0` while `Task A` is on `Core 1`, are `Task A` and `Task C` taking turns or truly running simultaneously?
- **Solution:** [`solutions/04_unpinned_vs_pinned/04_unpinned_vs_pinned.ino`](solutions/04_unpinned_vs_pinned/04_unpinned_vs_pinned.ino)
