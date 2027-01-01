# Lab 4a — Queues (Producer / Consumer)

Passes integer values from `vProducerTask` to `vConsumerTask` using a FreeRTOS FIFO queue.

## Concept Explanation *(from Study Guide — Concept 4a: Queues, Part 1)*
- A **queue** is a fixed-length **FIFO mailbox** (first in, first out).
- `Send` **copies** data in; `Receive` **copies** data out — tasks communicate safely without sharing global variables.

**Block 1 — Handle variable:** `QueueHandle_t name;` (global ID card; declaration alone creates nothing).  
**Block 2 — Create:** `name = xQueueCreate(length, sizeof(itemType));` (check `!= NULL` before starting tasks).  
**Block 3 — Send:** `xQueueSend(name, &item, ticksToWait);` (arg 2 is an address `&item`; returns `pdPASS` if sent or `errQUEUE_FULL` / `pdFALSE` on timeout).  
**Block 4 — Receive:** `xQueueReceive(name, &item, ticksToWait)` (arg 2 is `&item`; returns `pdTRUE` when copied, `pdFALSE` on timeout — read your variable only after success).

## Problem
If one task produces numbers and another task prints them, sharing a global variable risks missing values or reading half-updated data. How do you pass values safely between tasks?

## Predict
Before uploading, answer:
1. Does `xQueueReceive(..., portMAX_DELAY)` waste CPU checking the queue while it is empty?
2. What numbers will print, and how often?
3. Does `vProducerTask` send a pointer to `value` or a **copy** of `value`?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3` (values arrived in order).
- **Serial Monitor:** `115200` baud.
- **Expected output *(passed on hardware)*:**
  ```text
  Queue is Created Successfully
  Received : 0
  Received : 1
  Received : 2
  Received : 3
  ```
  *(One new number every `1 s`.)*

## Why
- `xQueueCreate(5, sizeof(int))` allocates a queue for up to 5 integers and is checked for `NULL` before creating tasks (each with a `2048`-**byte** stack).
- `xQueueSend()` **copies** the integer into the queue buffer, so `value++` in the producer cannot corrupt what the consumer receives.
- `xQueueReceive(..., portMAX_DELAY)` puts `vConsumerTask` into the **Blocked** state until an item arrives (zero polling).
- *Note:* `4a_queues.ino` checks `== pdPASS` on `xQueueReceive()`. In FreeRTOS both `pdPASS` and `pdTRUE` equal `1`, though `pdTRUE` is the conventional constant for `Receive`/`Take`.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Change `xQueueCreate(5, sizeof(int))` to `xQueueCreate(5, sizeof(uint8_t))`:**
   - *Predicted result:* Queue copies only 1 byte per item, so numbers wrap/truncate past `255` (and on little-endian ESP32 read garbage upper bytes if not matched).
2. **Change `portMAX_DELAY` in `xQueueReceive()` to `0`:**
   - *Predicted result:* `vConsumerTask` never blocks, spinning continuously at `100%` of its CPU turn (polling) and starving idle/other equal-priority work.

- **Next →** [5a_semaphores](../5a_semaphores/README.md)

## Practice
Try the 4 progressive exercises (with solutions) in **[practice_questions/4a_queues/PRACTICE.md](../../practice_questions/4a_queues/PRACTICE.md)**.
