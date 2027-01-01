# Lab 4b — Queue Peek & Messages Waiting

Inspects how many items are inside a queue with `uxQueueMessagesWaiting()` and reads the front item **without removing it** using `xQueuePeek()`.

## Concept Explanation *(from Study Guide — Concept 4b: Queues, Part 2)*
- `xQueueReceive()` copies the front item out **and deletes it** from the queue.
- `xQueuePeek(q, &item, wait)` copies the front item out while **leaving it in the queue** — useful when a task wants to inspect the next item before deciding whether to consume it.
- `uxQueueMessagesWaiting(q)` returns how many items are currently queued right now (snapshot at call time).

## Predict
Before uploading, answer:
1. If `vInspectorTask` calls `xQueuePeek()` **twice in a row** before calling `xQueueReceive()`, will `Peek 1` and `Peek 2` print the same value or different values?
2. What will `Waiting` print right after `vInspectorTask` removes the only item in the queue?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Waiting = 0
  Peek 1 (still in queue) = 10.0
  Peek 2 (same item)      = 10.0
  Removed with Receive    = 10.0
  Waiting = 0
  Peek 1 (still in queue) = 20.0
  ```
  *(Initial `Waiting` may print `0` or `1` depending on whether `vProducerTask` runs first.)*

## Why
- `xQueuePeek()` leaves the queue count unchanged, so the second peek returns the exact same front item (`10.0`).
- Only `xQueueReceive()` removes `10.0` from `msgQueue`, so the next loop waits up to `2 s` for `20.0`.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace both `xQueuePeek()` calls with `xQueueReceive()`:**
   - *Predicted result:* Each call removes an item, so `vInspectorTask` blocks waiting for `20.0` on the second call and `30.0` on the third (consuming 3 items per loop instead of 1).
2. **Slow `vInspectorTask`'s delay to `5000 ms` while `vProducerTask` stays at `2000 ms`:**
   - *Predicted result:* `Waiting` climbs toward `5` as unread items accumulate in the `5`-slot queue.

## Practice
Try the matching exercises in **[practice_questions/04_queues/PRACTICE.md](../../practice_questions/04_queues/PRACTICE.md)**.

- **Next →** [5b_semaphore_get_count](../5b_semaphore_get_count/README.md)
