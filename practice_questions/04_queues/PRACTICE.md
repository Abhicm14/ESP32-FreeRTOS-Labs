# Concept 4 — Queues (`4a → 4b → 4c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`4a`) → Intermediate (`4b`) → Advanced (`4c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 4a — Basic: Send, Receive, Full & Timeout `0`

### Send a Count Through a Queue
- **Goal:** Create a length-`5` queue of `int`. Send `0, 1, 2, ...` every `500 ms`; block with `portMAX_DELAY` in the consumer.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `Received: 0`, `Received: 1`, ... every `500 ms`.
- **Hint:** Check `countQueue == NULL` before creating tasks and `xQueueReceive(...) == pdTRUE` before printing.
- **Why question:** Why does `xQueueSend()` take `&count` instead of `count`?
- **Solution:** [`solutions/01_send_count/01_send_count.ino`](solutions/01_send_count/01_send_count.ino)

### Send a Button Press
- **Goal:** Poll `GPIO 16` (`INPUT_PULLDOWN`) every `50 ms`, edge-detect each press, and send press counts through a queue.
- **Wiring:** Pushbutton between `GPIO 16` and `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** Prints `Button press #1`, `Button press #2`, ... *(real buttons may bounce slightly)*.
- **Hint:** Track `bool prevPressed = false;` and send on `pressed && !prevPressed`.
- **Why question:** Why is a queue better than a global `pressCount` if several presses happen while the logger is busy?
- **Solution:** [`solutions/02_send_button_press/02_send_button_press.ino`](solutions/02_send_button_press/02_send_button_press.ino)

### Fill the Queue (Blocking Send)
- **Goal:** Length-`3` queue, `200 ms` producer with `portMAX_DELAY`, `1000 ms` consumer.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** First `3` sends finish quickly; then the producer blocks until the consumer frees a slot every `1000 ms`.
- **Hint:** Print `"Sent: <val>"` right after `xQueueSend()` returns.
- **Why question:** What happens to the CPU while `vFastProducer` is blocked on a full queue?
- **Solution:** [`solutions/03_fill_the_queue/03_fill_the_queue.ino`](solutions/03_fill_the_queue/03_fill_the_queue.ino)

### Drop Items Using Zero Timeout
- **Goal:** Same length-`3` queue, but pass timeout **`0`** to `xQueueSend()` and print `"Dropped: <val>"` when `!= pdPASS`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Producer never waits when full — it immediately prints `"Dropped: <val>"`.
- **Hint:** Use `if (xQueueSend(dataQueue, &value, 0) == pdPASS) ... else ...`.
- **Why question:** When would real firmware *want* to drop data with timeout `0` instead of blocking?
- **Solution:** [`solutions/04_drop_with_zero_timeout/04_drop_with_zero_timeout.ino`](solutions/04_drop_with_zero_timeout/04_drop_with_zero_timeout.ino)

---

## 4b — Intermediate: Peek & Waiting Count

### Inspect Without Removing
- **Goal:** Print `uxQueueMessagesWaiting(q)`, copy the front item without removing it (`xQueuePeek()`), then remove it with `xQueueReceive()`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Peeked (kept)` and `Received (removed)` print the exact same value (`10`, `20`, ...).
- **Hint:** Check `== pdTRUE` for both `xQueuePeek()` and `xQueueReceive()`.
- **Why question:** Why does calling `xQueuePeek()` twice return the same item both times?
- **Solution:** [`solutions/05_peek_and_waiting/05_peek_and_waiting.ino`](solutions/05_peek_and_waiting/05_peek_and_waiting.ino)

---

## 4c — Advanced: Static Mailbox & Urgent Front Send

### `xQueueCreateStatic`, `xQueueOverwrite` & `xQueueSendToFront`
- **Goal:** Use a static length-`1` queue (`xQueueOverwrite` keeps `200` over `100`) and jump `99` ahead of `1` with `xQueueSendToFront()`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `Latest mailbox value = 200`, then `cmdQ item = 99`, then `cmdQ item = 1`.
- **Hint:** Pass caller-allocated `latestStorage` and `&latestBuf` to `xQueueCreateStatic()`.
- **Why question:** Why is `xQueueOverwrite()` ideal for a "latest sensor reading" mailbox?
- **Solution:** [`solutions/06_overwrite_and_front/06_overwrite_and_front.ino`](solutions/06_overwrite_and_front/06_overwrite_and_front.ino)
