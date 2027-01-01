# Lab 4c — Advanced Queue APIs

Demonstrates static queues (`xQueueCreateStatic`), length-`1` overwrite mailboxes (`xQueueOverwrite`), urgent priority insertion (`xQueueSendToFront`), clearing (`xQueueReset`), and freeing (`vQueueDelete`).

## Concept Explanation *(from Study Guide — Concept 4c: Queues, Part 3)*
- **`xQueueCreateStatic()`:** uses caller-supplied arrays instead of heap memory (zero fragmentation / deterministic RAM).
- **`xQueueOverwrite()`:** for length-`1` queues only — always replaces the old value with the newest reading (never blocks).
- **`xQueueSendToFront()`:** inserts an urgent message ahead of normal FIFO items.
- **`xQueueReset()` / `vQueueDelete()`:** flush pending items / free heap-allocated queues.
- **`xQueueSendFromISR()` / `xQueueReceiveFromISR()`:** non-blocking ISR variants using `&woken` + `portYIELD_FROM_ISR(woken)` (wired to a real button ISR in `projects/03_button_interrupt_project`).

## Predict
Before uploading, answer:
1. After `xQueueOverwrite(latestQ, &t1)` (`24.0`) followed by `xQueueOverwrite(latestQ, &t2)` (`25.5`), which value does `xQueueReceive()` return?
2. After `xQueueSend(cmdQ, &normal, 0)` (`1`) followed by `xQueueSendToFront(cmdQ, &urgent, 0)` (`99`), which value comes out first?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  xQueueOverwrite kept newest = 25.5
  First out after SendToFront = 99
  After Reset, waiting = 0
  cmdQ deleted; demo complete (idling).
  ```

## Why
- Static allocation avoids heap exhaustion in long-running firmware, `xQueueOverwrite()` keeps sensors fresh without backlogs, and `xQueueSendToFront()` lets emergency commands jump ahead of routine logs.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `xQueueSendToFront(cmdQ, &urgent, 0)` with `xQueueSend(cmdQ, &urgent, 0)`:**
   - *Predicted result:* `First out` becomes `1` (normal FIFO order) instead of `99`.

## Practice
Try the matching exercises in **[practice_questions/04_queues/PRACTICE.md](../../practice_questions/04_queues/PRACTICE.md)**.

- **Next →** [5c_counting_semaphore_and_isr](../5c_counting_semaphore_and_isr/README.md)
