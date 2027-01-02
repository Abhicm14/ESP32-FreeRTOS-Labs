# Advanced Lab — Task State Debugging (`eTaskGetState`)

Reads and prints a task's live scheduler state (`eRunning`, `eReady`, `eBlocked`, `eSuspended`, `eDeleted`) using `eTaskGetState()`.

## Concept Explanation *(from Study Guide — Concept 3: Scheduler Automates the Superloop, Part 0)*
- Every FreeRTOS task lives in one state at a time: **Running**, **Ready**, **Blocked**, **Suspended**, or **Deleted**.
- `eTaskGetState(handle)` returns an `eTaskState` enum — useful for debugging stuck or suspended tasks.

## Predict
Before uploading, answer:
1. While `vTargetTask` sits inside `vTaskDelay(pdMS_TO_TICKS(1500))`, which state name will `vMonitorTask` print?
2. After `step == 3` calls `vTaskSuspend(targetHandle)`, what state name prints until `step == 6` resumes it?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Target state = eBlocked
  Target state = eBlocked
  Suspended targetHandle
  Target state = eSuspended
  Target state = eSuspended
  Target state = eSuspended
  Resumed targetHandle
  Target state = eReady
  ```
  *(Right after resume, state may print `eReady` or `eBlocked` depending on scheduling order.)*

## Why
- `eTaskGetState()` gives direct visibility into the scheduler's internal state machine without altering task timing (unlike busy polling).

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `eTaskGetState(targetHandle)` with `eTaskGetState(NULL)`:**
   - *Predicted result:* Always prints `eRunning` because `vMonitorTask` is asking about **itself** while executing that line!

## Practice
Try the matching exercises in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)**.

- **Next →** [1c_pinned_core_and_stack_watermark](../../03_advanced/1c_pinned_core_and_stack_watermark/README.md)
