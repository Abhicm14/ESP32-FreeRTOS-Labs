# Lab 2a — Context Switch (Basic)

Shows **how FreeRTOS switches between two tasks** using simple code and two private counters.

![How a Context Switch Works](context_switch_2a.png)

## Hardware
Standalone ESP32-DevKitC (no wiring needed — Serial Monitor at `115200` baud).

## Plain-Text Explanation (Step by Step)
1. **Two tasks, one CPU core, two private stacks:** Both tasks are pinned to **Core 1** using `xTaskCreatePinnedToCore(..., 1)` so they genuinely share one core instead of running in parallel on Cores 0 and 1. `vTaskA` owns `countA` and `vTaskB` owns `countB` — they never share a variable.
2. **Task A runs:** It adds 1 to `countA`, prints it, and calls `vTaskDelay(pdMS_TO_TICKS(100))`.
3. **Switch happens automatically:** You do **not** call any switch API. The FreeRTOS kernel saves Task A's CPU registers and stack pointer onto Task A's stack.
4. **Task B runs:** The kernel restores Task B's saved state. Task B adds 1 to `countB`, prints it, and sleeps for `300 ms`.
5. **Back to Task A:** After `100 ms`, the kernel restores Task A right where it stopped. `countA` continues from `1` to `2` (never resets to `0`).

## Simple Text Timeline
```text
0 ms    : Task A prints 1 -> blocks 100 ms
0 ms    : Task B prints 1 -> blocks 300 ms
100 ms  : Task A prints 2 -> blocks 100 ms
200 ms  : Task A prints 3 -> blocks 100 ms
300 ms  : Task A prints 4, Task B prints 2
```

## Expected Serial Output (`115200` baud)
```text
Task A: 1
Task B: 1
Task A: 2
Task A: 3
Task A: 4
Task B: 2
```
*(Exact order between `Task A` and `Task B` when both wake on the same tick — such as `0 ms` and `300 ms` — is **not guaranteed**, because both tasks have equal priority `1`. Either line may print first.)*

## What This Proves
- Both tasks take turns automatically.
- Each task remembers its own variables when paused and resumed.
- Calling `vTaskDelay()` is what gives the CPU to other tasks.

*Note: Ready-to-compile Arduino IDE example (ESP32 DevKit) — not yet verified on hardware.*
