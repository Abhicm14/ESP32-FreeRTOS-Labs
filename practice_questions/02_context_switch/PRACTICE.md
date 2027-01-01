# Concept 2 — Context Switch (`2a → 2b → 2c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`2a`) → Intermediate (`2b`) → Advanced (`2c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 2a — Basic: Private Stacks & Sharing One Core

### Two Private Counters on Core 1
- **Goal:** Run two tasks pinned to **Core 1** (`vTaskA` every `300 ms`, `vTaskB` every `700 ms`), each incrementing its own local counter starting at `0`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Task A` increments roughly twice as often as `Task B`. Neither counter resets. Print order on shared ticks is not guaranteed.
- **Hint:** Declare `countA` inside `vTaskA` and `countB` inside `vTaskB`, and pin both to Core `1`.
- **Why question:** Why does `countA` keep its previous value after `Task B` takes the CPU?
- **Solution:** [`solutions/01_two_counters_core1/01_two_counters_core1.ino`](solutions/01_two_counters_core1/01_two_counters_core1.ino)

### Prove Both Tasks Share Core 1
- **Goal:** Print `xPortGetCoreID()` on every line from both Core-1 tasks.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line from both tasks reports `Core 1`.
- **Hint:** Call `xPortGetCoreID()` inside each task loop.
- **Why question:** Why must we prove both tasks share Core `1` when demonstrating a context switch?
- **Solution:** [`solutions/02_two_counters_with_core_id/02_two_counters_with_core_id.ino`](solutions/02_two_counters_with_core_id/02_two_counters_with_core_id.ino)

### Three Tasks with Private Counters on One Core
- **Goal:** Run three tasks pinned to **Core 1** (`Fast`: `200 ms`, `Medium`: `500 ms`, `Slow`: `1000 ms`), each keeping its own local counter and printing core ID.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Every line reports `Core 1`; roughly `5` `Fast` and `2` `Medium` lines appear per `1` `Slow` line.
- **Hint:** Call `xTaskCreatePinnedToCore(..., 2048, NULL, 1, NULL, 1)` three times.
- **Why question:** Does adding a third task require manual switching code? Why or why not?
- **Solution:** [`solutions/03_three_tasks_core1/03_three_tasks_core1.ino`](solutions/03_three_tasks_core1/03_three_tasks_core1.ino)

### Unpinned vs Pinned (Three Tasks)
- **Goal:** Pin `Task A` and `Task B` to Core `1`, and create `Task C` unpinned with `xTaskCreate()`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware — `Task C` core may vary per run/board)*:** `Task A` and `Task B` always print `Core 1`; `Task C` prints `0` or `1`.
- **Hint:** Use `xTaskCreatePinnedToCore(..., 1)` for A/B and `xTaskCreate(...)` for C.
- **Why question:** If `Task C` runs on Core `0` while `Task A` runs on Core `1`, are they taking turns or running simultaneously?
- **Solution:** [`solutions/04_unpinned_vs_pinned/04_unpinned_vs_pinned.ino`](solutions/04_unpinned_vs_pinned/04_unpinned_vs_pinned.ino)

---

## 2b — Intermediate: Switching at Block Points

### Instant Switch Inside `xQueueSend()`
- **Goal:** Pin `vSender` (priority `1`) and `vReceiver` (priority `2`) to Core `1` using a length-`4` queue.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Receiver woke immediately with N` prints right after `Sender sending N`, before `vSender` reaches `vTaskDelay(1000)`.
- **Hint:** Use `portMAX_DELAY` inside `xQueueReceive()` and keep `vReceiver` priority higher (`2 > 1`).
- **Why question:** Why does `vReceiver` preempt `vSender` right inside `xQueueSend()` instead of waiting for `vSender`'s delay?
- **Solution:** [`solutions/05_queue_switch_point/05_queue_switch_point.ino`](solutions/05_queue_switch_point/05_queue_switch_point.ino)

---

## 2c — Advanced: Switching From an Interrupt

### ISR Handoff with `portYIELD_FROM_ISR`
- **Goal:** Attach a rising-edge ISR on `GPIO 4` (`INPUT_PULLDOWN`) that calls `xSemaphoreGiveFromISR()` and `portYIELD_FROM_ISR(woken)` to wake a priority-`2` handler task immediately.
- **Wiring:** Pushbutton between `GPIO 4` and `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware — real switches may bounce)*:** `"ISR woke handler immediately!"` prints on each rising edge.
- **Hint:** Mark the ISR `IRAM_ATTR` and never call `Serial.print()` inside it.
- **Why question:** What happens if you omit `portYIELD_FROM_ISR(woken)` at the end of the ISR?
- **Solution:** [`solutions/06_isr_yield_handoff/06_isr_yield_handoff.ino`](solutions/06_isr_yield_handoff/06_isr_yield_handoff.ino)
