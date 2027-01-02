# Foundation — Why FreeRTOS Is Needed (No FreeRTOS APIs)

> **Concept-only intro here; full Blocks + examples in PDF Part 0.**  
> See [FreeRTOS 10 Concepts — Study Guide (PDF)](../resources/FreeRTOS_10_Concepts_Study_Guide.pdf) (Part 0) for full blocks, skeletons, and code references.

Before writing your first task, understand **why** a plain Arduino `loop()` gets stuck and what a real-time scheduler changes. No FreeRTOS APIs are used in this folder.

**Quick Arduino reference:** New to `setup()`, `loop()`, `pinMode()`, `digitalWrite()`, or `Serial`? Keep the cheat sheet below handy!

![ESP32 Programming Cheat Sheet](esp32_arduino_cheat_sheet.png)

---

## Concept 1 — Single-Core Reality (Foundation)
- One CPU core executes **one instruction stream at a time**.
- In a single superloop, your code decides every turn manually — if Job A waits for 3 seconds, Job B stops for all 3 seconds.
- On ESP32, the chip actually has **two cores** (Core 0 and Core 1), so two jobs can run at the same time — and inside each core, the single-core rule still applies.

## Concept 2 — Non-Blocking Timing (Foundation)
- A busy-wait loop wastes CPU time doing nothing while blocking every other job.
- A non-blocking design lets a waiting job **sleep (block)** on time so other work can use the CPU immediately.
- Instead of pausing the whole program, each job only waits for its own turn.

## Concept 3 — Scheduler Automates the Superloop (Foundation)
- In a manual superloop, timing errors are silent and adding one new feature can break every delay.
- A **scheduler** (kernel code built into ESP32) keeps track of which jobs are **Ready**, **Running**, or **Blocked**.
- Whenever a running job waits for time or an event, the scheduler automatically switches to the next ready job — you never write manual switch code.

## Concept 4 — Tick (Foundation)
- A hardware timer interrupt called the **tick** fires at a steady heartbeat (every **1 ms** by default on ESP32 Arduino).
- On each tick, the scheduler checks whether any sleeping job is ready to wake up.
- All scheduling waits and timeouts count ticks rather than raw milliseconds.

---

## See the Problem First (Plain Arduino — Zero FreeRTOS)
Try the tiny blocking sketch in **[superloop_problem/](superloop_problem/README.md)** to watch a `delay(3000)` freeze Serial output and LED updates in a normal Arduino `loop()`.

- **Prerequisite:** Basic Arduino `setup()`, `loop()`, `digitalWrite()`, and `Serial`.
- **Next →** [superloop_problem](superloop_problem/README.md) — start the main beginner path by seeing the problem first!
