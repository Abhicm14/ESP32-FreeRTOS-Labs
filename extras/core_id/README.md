# Lab — Core ID Identification (`xPortGetCoreID()`) (Optional, for Later)

> **Optional, for later.** Start with the main beginner path (`superloop` → `1a` → `2a` → `3a` → `4a` → `5a` → `6a`). Come back here when you want to see which ESP32 core runs an unpinned task.

Creates two **unpinned** tasks and prints which ESP32 core (`0` or `1`) runs each one — preparing you to understand why Lab `2a` pins tasks to Core 1 and how core assignment works later in `03_advanced/`.

## Concept Explanation *(from Study Guide — Concept 1: Single-Core Reality & Core ID, Part 0)*
- Inside any single core, only **one instruction stream** runs at a time.
- The **ESP32 has 2 cores** (`Core 0` and `Core 1`), so two tasks can truly run at the exact same instant — one per core.
- Single-core rules still apply inside each core.

**Core ID line:**
```cpp
int core = xPortGetCoreID(); // returns 0 or 1 on ESP32
```
- Use this to **prove** which core is running your code before you learn core pinning (`xTaskCreatePinnedToCore`).

## Problem
An ESP32 has **two** CPU cores (`Core 0` and `Core 1`). When you create tasks with `xTaskCreate()` (without pinning), how do you see which core is actually running each task?

## Predict
Before uploading, answer:
1. Guess which core (`0` or `1`) `Task 1` and `Task 2` will report — and whether both will land on the same core or different cores. *(Write down your guess first; unpinned results can vary per run or board.)*
2. Does `xTaskCreate()` guarantee that two tasks share the same core?

## Run
- **Wiring:** Standalone ESP32-DevKitC (no external wiring).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware — values can vary per run/board)*:**
  ```text
  Task 1 running on Core <0 or 1>
  Task 2 running on Core <0 or 1>
  ```
  *(Prints once per second for each task. Record the exact core numbers your board prints!)*

## Why
- `xPortGetCoreID()` returns `0` or `1` depending on which ESP32 CPU core is currently running that line of code.
- Because `xTaskCreate()` does **not** pin tasks to a core, the scheduler may place `Task 1` and `Task 2` on different cores or the same core — which is why Lab `2a` uses `xTaskCreatePinnedToCore(..., 1)` to prove a true single-core context switch.
- Stack size `2048` is in **bytes** on ESP32 Arduino.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Replace `xTaskCreate(...)` with `xTaskCreatePinnedToCore(..., 1)` for both tasks:**
   - *Predicted result:* Both `Task 1` and `Task 2` always report `Core 1`.
2. **Pin `Task 1` to Core `0` and `Task 2` to Core `1`:**
   - *Predicted result:* `Task 1` always reports `Core 0` and `Task 2` always reports `Core 1`.

- **Next →** [2a_context_switch](../../01_basic/2a_context_switch/README.md) — pin two tasks to Core 1 to watch a true context switch!
