# ESP32 FreeRTOS Labs

A hands-on, **non-repetitive** FreeRTOS learning repository on **ESP32-DevKitC (WROOM-32)** using the Arduino-ESP32 framework.

## Start here: Foundation (5-Minute Concept Intro)

1. Read **[00_foundation/README.md](00_foundation/README.md)** first — **zero FreeRTOS APIs**, just why a plain Arduino `loop()` gets stuck and how a scheduler fixes it *(includes the [ESP32 Arduino Cheat Sheet](00_foundation/esp32_arduino_cheat_sheet.png))*.
2. Optionally flash **[00_foundation/superloop_problem](00_foundation/superloop_problem/README.md)** *(plain Arduino, zero FreeRTOS)* to watch `delay(3000)` block everything else.
3. Open **Arduino IDE 2.x**, select **ESP32 Dev Module**, set Serial Monitor to **`115200` baud**, then work straight through **`01_basic/`**:
   - **[1a — Task Creation](01_basic/1a_task_creation/README.md):** `xTaskCreate`, `vTaskDelay`
   - **[Traffic Light Timing](01_basic/traffic_light_timing/README.md):** Easy multi-LED practice *(reuses `1a` APIs only)*
   - **[Traffic Light Helper](01_basic/traffic_light_helper/README.md):** Clean helper refactor *(reuses `1a` APIs only)*
   - **[Core ID](01_basic/core_id/README.md):** See which ESP32 core runs each unpinned task (`xPortGetCoreID` / `getCoreID`)
   - **[2a — Context Switch](01_basic/2a_context_switch/README.md):** Two tasks sharing Core 1 with private stacks
   - **[3a — Priorities & Preemption](01_basic/3a_priorities_and_preemption/README.md):** Priority `2` preempts priority `1` on Core 1
   - **[4a — Queues](01_basic/4a_queues/README.md):** Safe producer → consumer data passing
   - **[5a — Binary Semaphores](01_basic/5a_semaphores/README.md):** Task-to-task event signaling
   - **[6a — Mutexes](01_basic/6a_mutexes/README.md):** Protecting shared data *(+ dual-core failure demo in [`6a_mutex_race_demo/`](01_basic/6a_mutexes/6a_mutex_race_demo/README.md))*

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **Hardware tested (passed on `ESP32-D0WD-V3`):** **`1a_task_creation`** *(Serial checked; LED tested on onboard `GPIO 2` in a temp copy, external `GPIO 4` not tested)*, **`2a_context_switch`** *(both tasks reported Core 1)*, **`3a_priorities_and_preemption`** *(onboard LED blinked)*, **`4a_queues`** *(values in order)*, **`5a_semaphores`**, and **`6a_mutex_race_demo`** *(5 runs without mutex: `101118–101184`; with mutex: `200000` every run)*. **Not tested on hardware:** everything else (including `superloop_problem`, `traffic_light_timing`, `traffic_light_helper`, `core_id`, plain `6a_mutexes`, all Intermediate labs, both projects, and the `1a` practice solutions). All "Break it" predictions remain untested.

---

## Where to Go Next

- **[ROADMAP.md](ROADMAP.md)** — Full repository folder tree, study-guide → folder mapping, and API progress tracker
- **[practice_questions/](practice_questions/README.md)** — Topic-wise practice exercises & compiled solutions (currently [`1a_task_creation`](practice_questions/1a_task_creation/PRACTICE.md))
- **[FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf)** — 71-page level-wise study guide (Parts 0–7, illustrated)
- **[ESP32 FreeRTOS Cheat Sheet (PNG)](resources/esp32_freertos_cheat_sheet.png)** — One-page API quick reference
- **[ESP32 Arduino Cheat Sheet (PNG)](00_foundation/esp32_arduino_cheat_sheet.png)** — One-page ESP32 Arduino language & pinout reference
- **[Projects](ROADMAP.md#applied-projects)** — [Project 01: Temperature Alert System](projects/01_temperature_alert_system/README.md) *(requires Adafruit DHT sensor library)* and [Project 02: Home Security Alarm FSM](projects/02_home_security_alarm_fsm/README.md)

---

## Author

**Abhishek C M** — Embedded Systems & Firmware Engineer  
[GitHub](https://github.com/Abhicm14)
