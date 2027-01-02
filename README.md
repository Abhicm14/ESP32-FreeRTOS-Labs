# ESP32 FreeRTOS Labs

A hands-on, **non-repetitive** FreeRTOS learning repository on **ESP32-DevKitC (WROOM-32)** using the Arduino-ESP32 framework.

## Start here: Main Beginner Path

Read **[00_foundation/README.md](00_foundation/README.md)** first if you are new (5-minute intro, zero FreeRTOS code).

Open **Arduino IDE 2.x**, choose **ESP32 Dev Module**, set Serial Monitor to **`115200` baud**, and follow these **7 steps in order**:

1. **[Superloop Problem](00_foundation/superloop_problem/README.md)** — plain Arduino sketch showing how `delay(3000)` blocks everything else
2. **[1a — Task Creation](01_basic/1a_task_creation/README.md)** — create your first task (`xTaskCreate`, `vTaskDelay`)
3. **[2a — Context Switch](01_basic/2a_context_switch/README.md)** — two tasks sharing Core 1 with private stacks
4. **[3a — Priorities & Preemption](01_basic/3a_priorities_and_preemption/README.md)** — priority `2` interrupts priority `1` on Core 1
5. **[4a — Queues](01_basic/4a_queues/README.md)** — send data safely from one task to another
6. **[5a — Binary Semaphores](01_basic/5a_semaphores/README.md)** — send a simple event signal between tasks
7. **[6a — Mutexes](01_basic/6a_mutexes/README.md)** — protect shared data so two tasks do not collide

Each lab has a **Next** link to the step after it.

---

## Optional, for Later

Finish the 7 steps above first. All other labs below are **optional, for later**:

- **Extra Basic practice:**
  - **[Traffic Light Timing](01_basic/traffic_light_timing/README.md)** — multi-LED timing using only `1a` APIs
  - **[Traffic Light Helper](01_basic/traffic_light_helper/README.md)** — cleaner helper-function version of the traffic light
  - **[Core ID](01_basic/core_id/README.md)** — print which ESP32 core runs an unpinned task (`xPortGetCoreID`)
  - **[6a Mutex Race Demo](01_basic/6a_mutexes/6a_mutex_race_demo/README.md)** — see lost counts on two cores without a mutex
- **More levels & topics** *(all optional, for later)*:
  - **[02_intermediate/](ROADMAP.md#intermediate-02_intermediate)** — task parameters, block points, exact timing, suspend/resume, tick math, yield/delete, `3b`–`6b`
  - **[03_advanced/](ROADMAP.md#advanced-03_advanced)** — task states, core pinning, stack watermark, ISRs, `3c`–`6c`
  - **[04_interrupts_and_timers/](04_interrupts_and_timers/01_software_timers/README.md)** — software timers
  - **[Projects](ROADMAP.md#applied-projects)** — [Project 01: Temperature Alert System](projects/01_temperature_alert_system/README.md) *(needs Adafruit DHT sensor library)*, [Project 02: Home Security Alarm FSM](projects/02_home_security_alarm_fsm/README.md), [Project 03: Button Interrupt Upgrade](projects/03_button_interrupt_project/README.md)

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **Hardware tested (passed on `ESP32-D0WD-V3`):** **`1a_task_creation`** *(earlier version before the `pdPASS` check; Serial checked, LED tested on onboard `GPIO 2` in a temp copy, external `GPIO 4` not tested)*, **`2a_context_switch`** *(both tasks reported Core 1)*, **`3a_priorities_and_preemption`** *(onboard LED blinked)*, **`4a_queues`** *(values in order)*, **`5a_semaphores`**, and **`6a_mutex_race_demo`** *(5 runs without mutex: `101118–101184`; with mutex: `200000` every run)*. **Not tested on hardware (Compiled only):** all other labs, all 3 projects, and all 42 practice solutions. All "Break it" predictions remain untested.

---

## Study Guides & Practice

- **[ROADMAP.md](ROADMAP.md)** — Full repository folder tree, study-guide → folder mapping, and API progress tracker
- **[practice_questions/](practice_questions/README.md)** — Concept-organized exercises & **42** compiled solutions (`01_tasks` → `07_interrupts_and_timers`)
- **[FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf)** — 71-page level-wise study guide (Parts 0–7, illustrated)
- **[ESP32 FreeRTOS Cheat Sheet (PNG)](resources/esp32_freertos_cheat_sheet.png)** — One-page API quick reference
- **[ESP32 Arduino Cheat Sheet (PNG)](00_foundation/esp32_arduino_cheat_sheet.png)** — One-page ESP32 Arduino language & pinout reference

---

## Author

**Abhishek C M** — Embedded Systems & Firmware Engineer  
[GitHub](https://github.com/Abhicm14)
