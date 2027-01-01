# Lab 1c — Pinned Core & Stack High-Water Mark

Pins two tasks to **Core 0** (`2048` B) and **Core 1** (`3072` B) and prints each task's **stack high-water mark** using `uxTaskGetStackHighWaterMark(NULL)`.

## Concept Explanation *(from Study Guide — Concept 1c: Tasks, Part 3)*
- `xTaskCreatePinnedToCore(..., core)` binds a task permanently to `Core 0` or `Core 1`.
- `uxTaskGetStackHighWaterMark(NULL)` returns the **minimum free stack ever remaining** since the task started.
- On **ESP32 Arduino**, `StackType_t` is `uint8_t`, so both the stack size argument and the high-water mark are in **bytes** (whereas many upstream FreeRTOS ports use words).

## Predict
Before uploading, answer:
1. `Core0Task` has a `2048`-byte stack and `Core1Task` has a `3072`-byte stack, doing identical work. Roughly how much larger will `Core1Task`'s high-water mark be?
2. Does a **smaller** high-water mark mean the task is safer or closer to overflowing its stack?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware — exact byte counts vary)*:**
  ```text
  Core0Task | Core 0 | min free stack = <bytes> bytes
  Core1Task | Core 1 | min free stack = <~1024 more bytes> bytes
  ```

## Why
- Measuring your real high-water mark lets you size stacks safely — aim for **≳512 bytes free** margin under worst-case calls.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Add a large local array `char buf[1024];` inside `vPinnedTask` (and use `buf[0] = 'x';` so the compiler keeps it):**
   - *Predicted result:* `Core0Task`'s free stack drops sharply (risking stack-overflow panic with `Serial`), proving why big buffers belong in globals/heap instead of task stacks.

## Practice
Try the matching exercises in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)**.

- **Next →** [2c_interrupts_and_yield_from_isr](../2c_interrupts_and_yield_from_isr/README.md)
