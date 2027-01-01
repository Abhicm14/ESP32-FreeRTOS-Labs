# Lab 2a — Context Switch (Basic)

Shows how the FreeRTOS kernel switches between two equal-priority tasks sharing **Core 1**, each with its own private counter.

![How a Context Switch Works](context_switch_2a.png)

## Concept Explanation *(from Study Guide — Concept 2a: Context Switch, Part 1)*
- A **context switch** stops Task A and starts Task B.
- Task A resumes later **at the exact line where it stopped** — your code never calls a switch API; the kernel does it automatically.

**Block 1 — Save step (Task A):**
- The kernel saves Task A's CPU registers and stack pointer onto Task A's **own private stack**.

**Block 2 — Restore step (Task B):**
- The kernel loads Task B's stack pointer, restores Task B's registers, and resumes Task B right where it left off.

## Problem
When two tasks share one CPU core, how can Task A pause mid-job, let Task B run, and later continue without losing its own local variable?

## Predict
Before uploading, answer:
1. Both tasks run at priority `1` on Core 1 — `Task A` delays `100 ms`, `Task B` delays `300 ms`. Roughly how many times does `Task A` print for each `Task B` print?
2. Does `countA` reset back to `0` after `Task B` runs?
3. When both tasks wake on the same tick (`0 ms`, `300 ms`), is the print order between `Task A` and `Task B` guaranteed?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3` (both tasks reported **Core 1**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(passed on hardware)*:**
  ```text
  Task A: 1
  Task B: 1
  Task A: 2
  Task A: 3
  Task A: 4
  Task B: 2
  ```
  *(Exact order between `Task A` and `Task B` on shared ticks like `0 ms` and `300 ms` is **not guaranteed** because both have equal priority `1`.)*

## Why
- Both tasks are pinned to **Core 1** with `xTaskCreatePinnedToCore(..., 1)` so they genuinely share one CPU core instead of running simultaneously on Cores 0 and 1.
- You do **not** call any context-switch API. When a task calls `vTaskDelay()`, the FreeRTOS kernel saves its CPU registers and stack pointer onto its own private stack (`2048` **bytes**), then restores the other ready task.
- Because `countA` and `countB` live on separate private stacks, neither resets or overwrites the other.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Replace `xTaskCreatePinnedToCore(..., 1)` with unpinned `xTaskCreate(...)`:**
   - *Predicted result:* On dual-core ESP32, the two tasks can execute simultaneously on Cores 0 and 1 — so seeing interleaved output no longer proves a single-core context switch.
2. **Comment out `vTaskDelay(pdMS_TO_TICKS(100))` in `vTaskA`:**
   - *Predicted result:* `Task A` never voluntarily blocks; on equal priority with time slicing it still prints far faster than `Task B`, flooding Serial and risking starving lower-priority work/watchdog on the core.

- **Next →** [3a_priorities_and_preemption](../3a_priorities_and_preemption/README.md)

## Practice
Try the 4 progressive exercises (with solutions) in **[practice_questions/2a_context_switch/PRACTICE.md](../../practice_questions/2a_context_switch/PRACTICE.md)**.
