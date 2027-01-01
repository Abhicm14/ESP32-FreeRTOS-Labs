# Lab 3a — Practice Exercises (4 Levels)

Four short exercises using **only concepts taught up to Lab 3a**: `xTaskCreatePinnedToCore()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `xTaskGetTickCount()`, and task priorities.

> **Hardware Status:** All 4 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Preemption on Core 1
- **Goal:** Run `vLowTask` (priority `1`, prints every `300 ms`) and `vHighTask` (priority `2`, runs a `400 ms` busy loop via `xTaskGetTickCount()` then blocks `1500 ms`), both pinned to **Core 1**.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `LOW` does **not** print between `>>> HIGH start` and `<<< HIGH done`, then prints ~`5` times while `vHighTask` blocks for `1500 ms`.
- **Hint:** Use a `while (xTaskGetTickCount() - start < pdMS_TO_TICKS(400)) {}` loop instead of `delay(400)` (because `delay()` calls `vTaskDelay()` and yields).
- **Why question:** Why does `vLowTask` pause mid-schedule while `vHighTask` is busy, and resume cleanly when `vHighTask` calls `vTaskDelay()`?
- **Solution:** [`solutions/01_preemption_core1/01_preemption_core1.ino`](solutions/01_preemption_core1/01_preemption_core1.ino)

---

## Level 2 — Swap the Priorities
- **Goal:** Keep the exact same two tasks from Level 1, but give `vFastTask` (prints every `300 ms`) **priority `2`** and `vHeavyTask` (`400 ms` busy loop) **priority `1`**, both on Core 1.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `FAST (prio 2)` prints right in the middle of `>>> HEAVY start` and `<<< HEAVY done`.
- **Hint:** Only change argument 5 (priority) in `xTaskCreatePinnedToCore()`.
- **Why question:** Why does `vHeavyTask` still end after about `400 ms` of wall-clock time even though `vFastTask` preempts it?
- **Solution:** [`solutions/02_swap_priorities/02_swap_priorities.ino`](solutions/02_swap_priorities/02_swap_priorities.ino)

---

## Level 3 — Three Priority Tiers
- **Goal:** Run three tasks on **Core 1** at priorities `3` (`Urgent`), `2` (`Normal`), and `1` (`Low`), each printing its priority and blocking `1000 ms`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** On the **very first round at boot**, `2. NORMAL (prio 2)` can appear **before** `1. URGENT (prio 3)` because `Normal` is created before `Urgent` and can preempt `setup()` (which runs at priority `1` on Core `1`) before `Urgent` exists. On **subsequent rounds**, when all three wake together, `1. URGENT (prio 3)` prints before `2. NORMAL (prio 2)`, which prints before `3. LOW (prio 1)`.
- **Hint:** Keep all three delays identical (`1000 ms`) and create the tasks in reverse order (`Low` → `Normal` → `Urgent`) so you can observe the boot-time preemption **and** verify priority wins on later rounds.
- **Why question:** Why can `NORMAL` print before `URGENT` on the first round, and why does `URGENT` always print first once all three tasks exist?
- **Solution:** [`solutions/03_three_priority_tiers/03_three_priority_tiers.ino`](solutions/03_three_priority_tiers/03_three_priority_tiers.ino)

---

## Level 4 — Starvation Experiment
- **Goal:** Pin `vHighTask` (priority `3`) and `vLowTask` (priority `1`) to **Core 1**. Keep `vHighTask` running continuously with **no `vTaskDelay()`** (controlled by `const bool HIGH_BLOCKS = false;`), then change `HIGH_BLOCKS` to `true` to restore blocking.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** With `HIGH_BLOCKS = false`, `LOW alive` stops printing completely because `vHighTask` never gives up Core `1` (keep it off Core `0` so Wi-Fi/system tasks aren't starved; depending on watchdog settings, a WDT warning/reset could occur). With `HIGH_BLOCKS = true`, both tasks print normally.
- **Hint:** Put `if (HIGH_BLOCKS) { vTaskDelay(pdMS_TO_TICKS(500)); }` inside `vHighTask`.
- **Why question:** Why is *"every task must block somewhere"* a strict FreeRTOS rule?
- **Solution:** [`solutions/04_starvation_experiment/04_starvation_experiment.ino`](solutions/04_starvation_experiment/04_starvation_experiment.ino)
