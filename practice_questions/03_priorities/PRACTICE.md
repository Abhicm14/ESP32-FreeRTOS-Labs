# Concept 3 — Priorities & Preemption (`3a → 3b → 3c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`3a`) → Intermediate (`3b`) → Advanced (`3c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 3a — Basic: Priorities, Preemption & Starvation

### Preemption on Core 1
- **Goal:** Run `vLowTask` (priority `1`, prints every `300 ms`) and `vHighTask` (priority `2`, `400 ms` busy loop via `xTaskGetTickCount()` then blocks `1500 ms`), both on Core `1`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `LOW` does **not** print between `>>> HIGH start` and `<<< HIGH done`, then prints ~`5` times while `vHighTask` blocks.
- **Hint:** Use a `while (xTaskGetTickCount() - start < pdMS_TO_TICKS(400)) {}` loop instead of `delay(400)`.
- **Why question:** Why does `vLowTask` pause while `vHighTask` is busy, and resume when `vHighTask` blocks?
- **Solution:** [`solutions/01_preemption_core1/01_preemption_core1.ino`](solutions/01_preemption_core1/01_preemption_core1.ino)

### Swap the Priorities
- **Goal:** Keep the same two tasks, but give `vFastTask` priority `2` and `vHeavyTask` (`400 ms` busy loop) priority `1`, both on Core `1`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `FAST (prio 2)` prints inside `>>> HEAVY start` and `<<< HEAVY done`.
- **Hint:** Only change argument 5 (priority) in `xTaskCreatePinnedToCore()`.
- **Why question:** Why does `vHeavyTask` still end after about `400 ms` of wall-clock time even though `vFastTask` preempts it?
- **Solution:** [`solutions/02_swap_priorities/02_swap_priorities.ino`](solutions/02_swap_priorities/02_swap_priorities.ino)

### Three Priority Tiers
- **Goal:** Run three tasks on Core `1` at priorities `3` (`Urgent`), `2` (`Normal`), and `1` (`Low`), each printing its priority and blocking `1000 ms`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** On the **very first round at boot**, `2. NORMAL (prio 2)` can appear **before** `1. URGENT (prio 3)` because `Normal` is created before `Urgent` and can preempt `setup()` (priority `1` on Core `1`). On **subsequent rounds**, `1. URGENT` prints before `2. NORMAL`, which prints before `3. LOW`.
- **Hint:** Create tasks in reverse order (`Low` → `Normal` → `Urgent`) with identical `1000 ms` delays.
- **Why question:** Why can `NORMAL` print before `URGENT` on the first round, and why does `URGENT` always print first once all three tasks exist?
- **Solution:** [`solutions/03_three_priority_tiers/03_three_priority_tiers.ino`](solutions/03_three_priority_tiers/03_three_priority_tiers.ino)

### Starvation Experiment
- **Goal:** Pin `vHighTask` (prio `3`) and `vLowTask` (prio `1`) to Core `1`. Toggle `const bool HIGH_BLOCKS` between `false` and `true`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** With `false`, `LOW alive` stops printing completely (WDT warning/reset possible depending on IDLE1 WDT config). With `true`, both tasks print normally.
- **Hint:** Keep pinned to Core `1` so Core `0` Wi-Fi/system tasks aren't starved.
- **Why question:** Why is *"every task must block somewhere"* a strict FreeRTOS rule?
- **Solution:** [`solutions/04_starvation_experiment/04_starvation_experiment.ino`](solutions/04_starvation_experiment/04_starvation_experiment.ino)

---

## 3b — Intermediate: Runtime Priority Get & Set

### Dynamically Toggle Task Priority
- **Goal:** Save `workerHandle` and let `vTuner` toggle `vWorker`'s priority between `1` and `3` every `2 s` using `vTaskPrioritySet()`, while `vWorker` prints `uxTaskPriorityGet(xTaskGetCurrentTaskHandle())`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Worker prio` alternates between `1` and `3` after each tuner update *(when raised to `3` on the exact tick `vWorker` wakes, `Worker prio = 3` can print before `Tuner set Worker prio -> 3`)*.
- **Hint:** Pass `workerHandle` by value (no `&`) to `vTaskPrioritySet()`.
- **Why question:** When might a real embedded app temporarily raise a task's priority at runtime?
- **Solution:** [`solutions/05_dynamic_priority_change/05_dynamic_priority_change.ino`](solutions/05_dynamic_priority_change/05_dynamic_priority_change.ino)

---

## 3c — Advanced: `configMAX_PRIORITIES`

### Check Priority Ceiling & Priority `0`
- **Goal:** Print `configMAX_PRIORITIES` (`25` on ESP32 Arduino) and run a priority-`0` task alongside a priority-`3` task on Core `1` (both blocking `1000 ms`).
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `configMAX_PRIORITIES = 25`, then `High prio = 3` and `Low prio = 0` every second.
- **Hint:** Priority `0` is **allowed** and shared with the Idle task — just make sure it blocks!
- **Why question:** Why should you normally avoid running non-blocking tasks at priority `configMAX_PRIORITIES - 1` (`24`)?
- **Solution:** [`solutions/06_max_priorities_check/06_max_priorities_check.ino`](solutions/06_max_priorities_check/06_max_priorities_check.ino)
