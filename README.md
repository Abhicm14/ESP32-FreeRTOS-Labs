# ESP32 FreeRTOS Labs

A hands-on, **non-repetitive** FreeRTOS learning repository on **ESP32-DevKitC (WROOM-32)** using the Arduino-ESP32 framework.

## Start here: Lab 1a

1. Open [01_basic/1a_task_creation/1a_task_creation.ino](01_basic/1a_task_creation/1a_task_creation.ino) in **Arduino IDE 2.x** and follow [its README](01_basic/1a_task_creation/README.md).
2. Select board **ESP32 Dev Module** (install `esp32` by Espressif Systems via Boards Manager).
3. Open Serial Monitor at **`115200` baud**, then work straight through **`1a → 6a`**:
   - **[1a — Task Creation](01_basic/1a_task_creation/README.md):** `xTaskCreate`, `vTaskDelay`
   - **[2a — Context Switch](01_basic/2a_context_switch/README.md):** Two tasks sharing Core 1 with private stacks
   - **[3a — Priorities & Preemption](01_basic/3a_priorities_and_preemption/README.md):** Priority `2` preempts priority `1` on Core 1
   - **[4a — Queues](01_basic/4a_queues/README.md):** Safe producer → consumer data passing
   - **[5a — Binary Semaphores](01_basic/5a_semaphores/README.md):** Task-to-task event signaling
   - **[6a — Mutexes](01_basic/6a_mutexes/README.md):** Protecting shared data

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **Hardware tested (passed on `ESP32-D0WD-V3`):** **`1a_task_creation`** *(Serial checked; LED tested on onboard `GPIO 2` in a temp copy, external `GPIO 4` not tested)*, **`2a_context_switch`** *(both tasks reported Core 1)*, **`3a_priorities_and_preemption`** *(onboard LED blinked)*, **`4a_queues`** *(values in order)*, **`5a_semaphores`**, and **`6a_mutex_race_demo`** *(5 runs without mutex: `101118–101184`; with mutex: `200000` every run)*. **Not tested on hardware:** everything else (including plain `6a_mutexes`, both projects, and the `1a` practice solutions). All "Break it" predictions remain untested.

---

## Where to Go Next

- **[ROADMAP.md](ROADMAP.md)** — Full repository folder tree, Parts 0–7 API checklist, and progress tracker
- **[PDF_AUDIT.md](PDF_AUDIT.md)** — Technical audit comparing the study guides against ESP32 dual-core code
- **[FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf)** — 71-page level-wise study guide (Parts 0–7, illustrated)
- **[Projects](ROADMAP.md#applied-projects)** — [Project 01: Temperature Alert System](projects/01_temperature_alert_system/README.md) *(requires Adafruit DHT sensor library)* and [Project 02: Home Security Alarm FSM](projects/02_home_security_alarm_fsm/README.md)

---

## Author

**Abhishek C M** — Embedded Systems & Firmware Engineer  
[GitHub](https://github.com/Abhicm14)
