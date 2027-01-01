# Lab 4a — Practice Exercises (4 Levels)

Four short exercises using **only concepts taught up to Lab 4a**: `xTaskCreate()`, `xTaskCreatePinnedToCore()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `xQueueCreate()`, `xQueueSend()`, `xQueueReceive()`, `portMAX_DELAY`, and timeout `0`.

> **Hardware Status:** All 4 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Send a Count Through a Queue
- **Goal:** Create a queue holding `5` integers. `vProducerTask` sends `0, 1, 2, ...` every `500 ms`; `vConsumerTask` blocks with `portMAX_DELAY` and prints each received value.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `Received: 0`, `Received: 1`, `Received: 2`, ... once every `500 ms` with no skipped values.
- **Hint:** Check `if (countQueue == NULL)` before creating the tasks, and check `xQueueReceive(...) == pdTRUE` before printing.
- **Why question:** Why does `xQueueSend()` take `&count` instead of `count`?
- **Solution:** [`solutions/01_send_count/01_send_count.ino`](solutions/01_send_count/01_send_count.ino)

---

## Level 2 — Send a Button Press
- **Goal:** Poll a pushbutton on `GPIO 16` (`INPUT_PULLDOWN`) every `50 ms`. On each rising edge (release → press), increment a press counter and send it through a queue to `vLoggerTask`.
- **Wiring:** Pushbutton between `GPIO 16` and `3.3V` (internal `INPUT_PULLDOWN` enabled).
- **Expected behavior *(not tested on hardware)*:** Nothing prints while idle. Each press prints `Button press #1`, `Button press #2`, ... *(real buttons may bounce slightly without debounce)*.
- **Hint:** Track `bool prevPressed = false;` and send only when `pressed && !prevPressed`.
- **Why question:** Why is a queue better than a shared global `pressCount` if a button is pressed several times while the logger is busy?
- **Solution:** [`solutions/02_send_button_press/02_send_button_press.ino`](solutions/02_send_button_press/02_send_button_press.ino)

---

## Level 3 — Fill the Queue (Blocking Send)
- **Goal:** Create a queue of length **`3`**. `vFastProducer` sends every `200 ms` with `portMAX_DELAY`; `vSlowConsumer` reads only once every `1000 ms`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** The first `3` sends succeed rapidly until the queue is full; after that, `vFastProducer` blocks inside `xQueueSend(..., portMAX_DELAY)` and can send only when `vSlowConsumer` removes one item every `1000 ms` (so no items are lost!).
- **Hint:** Print `"Sent: <val>"` right after `xQueueSend()` returns so you can watch the producer slow down to match the consumer once full.
- **Why question:** What happens to the CPU while `vFastProducer` is blocked inside `xQueueSend(..., portMAX_DELAY)` on a full queue?
- **Solution:** [`solutions/03_fill_the_queue/03_fill_the_queue.ino`](solutions/03_fill_the_queue/03_fill_the_queue.ino)

---

## Level 4 — Drop Items Using Zero Timeout
- **Goal:** Repeat Level 3 (length-`3` queue, `200 ms` producer, `1000 ms` consumer), but change the send timeout from `portMAX_DELAY` to **`0`**. If `xQueueSend()` does not return `pdPASS`, print `"Dropped: <val>"`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** While the queue is full, the producer never waits — it immediately prints `"Dropped: <val>"` and keeps looping every `200 ms`. The consumer still prints the older items that fit inside the queue.
- **Hint:** Use `if (xQueueSend(dataQueue, &value, 0) == pdPASS) { ... } else { Serial.print("Dropped: "); Serial.println(value); }`.
- **Why question:** When would a real firmware project *want* to drop data with timeout `0` instead of blocking with `portMAX_DELAY`?
- **Solution:** [`solutions/04_drop_with_zero_timeout/04_drop_with_zero_timeout.ino`](solutions/04_drop_with_zero_timeout/04_drop_with_zero_timeout.ino)
