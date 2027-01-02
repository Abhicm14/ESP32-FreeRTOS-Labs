# Roadmap & Test Status

Track every lab, its topic, and its test status.

> **Status key:** `✅ HW tested` = passed on `ESP32-D0WD-V3` with Arduino-ESP32 **3.3.12** ("Break it" predictions are untested) · `🛠️ Compiled` = compiles with Arduino-ESP32 **3.3.12** (`esp32:esp32:esp32`), not tested on hardware.

---

## Basic (`01_basic/`)

| Step | Topic | What you will learn | Status |
| :--- | :--- | :--- | :---: |
| [1a](01_basic/1a_task_creation/README.md) | Task Creation | Run your first task (`xTaskCreate`, `vTaskDelay`, `pdPASS` check) | 🛠️ Compiled *(earlier version HW tested on onboard `GPIO 2`; ext `GPIO 4` untested)* |
| [2a](01_basic/2a_context_switch/README.md) | Context Switch | Share Core 1 between two tasks with private stacks | ✅ HW tested *(both reported Core 1)* |
| [3a](01_basic/3a_priorities_and_preemption/README.md) | Priorities & Preemption | Priority `2` stops priority `1` on Core 1 until it blocks | ✅ HW tested *(onboard LED blinked)* |
| [4a](01_basic/4a_queues/README.md) | Queues | Send data safely from one task to another | ✅ HW tested *(values in order)* |
| [5a](01_basic/5a_semaphores/README.md) | Binary Semaphores | Send a simple event signal between two tasks | ✅ HW tested |
| [6a](01_basic/6a_mutexes/README.md) | Mutexes | Protect shared data so two tasks do not clash | 🛠️ Compiled |
| [6a demo](01_basic/6a_mutexes/6a_mutex_race_demo/README.md) | Dual-Core Race Demo | See lost counts without a mutex (`101118–101184` vs `200000`) | ✅ HW tested |

## Intermediate (`02_intermediate/`)

| Step | Topic | What you will learn | Status |
| :--- | :--- | :--- | :---: |
| [1b](02_intermediate/1b_task_parameters/README.md) | Task Parameters | Reuse one task function with `pvParameters` | 🛠️ Compiled |
| [2b](02_intermediate/2b_context_switch/README.md) | Context Switch Block Points | Watch an instant task switch at `xQueueSend()` | 🛠️ Compiled |
| [3b](02_intermediate/3b_task_priority_get_set/README.md) | Priority Get & Set | Read and change task priority while running | 🛠️ Compiled |
| [4b](02_intermediate/4b_queue_peek_and_waiting/README.md) | Queue Peek & Waiting | Look at the front item without removing it | 🛠️ Compiled |
| [5b](02_intermediate/5b_semaphore_get_count/README.md) | Semaphore Count & Timeout | Wait with a timeout and read the token count | 🛠️ Compiled |
| [6b](02_intermediate/6b_mutex_holder_and_inheritance/README.md) | Mutex Holder & Inheritance | Check mutex owner and see priority boost every cycle | 🛠️ Compiled |

## Advanced (`03_advanced/`)

| Step | Topic | What you will learn | Status |
| :--- | :--- | :--- | :---: |
| [1c](03_advanced/1c_pinned_core_and_stack_watermark/README.md) | Core Pinning & Stack Watermark | Pin tasks to Core `0`/`1` and check free stack bytes | 🛠️ Compiled |
| [2c](03_advanced/2c_interrupts_and_yield_from_isr/README.md) | Interrupts & Yield from ISR | Wake a task straight from a button interrupt | 🛠️ Compiled |
| [3c](03_advanced/3c_max_priorities_and_starvation/README.md) | Max Priorities & Starvation | Check `configMAX_PRIORITIES` and see starvation | 🛠️ Compiled |
| [4c](03_advanced/4c_queue_advanced_apis/README.md) | Advanced Queue APIs | Static queues, overwrite, send-to-front, reset, delete | 🛠️ Compiled |
| [5c](03_advanced/5c_counting_semaphore_and_isr/README.md) | Counting Semaphore & ISR | Count burst button events from an interrupt | 🛠️ Compiled |
| [6c](03_advanced/6c_recursive_and_static_mutex/README.md) | Recursive & Static Mutex | Nested locking without deadlock and zero-heap mutex | 🛠️ Compiled |

---

## Extras (`extras/`) — *all compiled, not tested on hardware*

- [00_foundation/README.md](00_foundation/README.md) — 5-minute concept intro (no FreeRTOS code)
- [00_foundation/superloop_problem](00_foundation/superloop_problem/README.md) — plain Arduino blocking `delay(3000)` demo
- [traffic_light_timing](extras/traffic_light_timing/README.md) — multi-LED timing using only `1a` APIs
- [traffic_light_helper](extras/traffic_light_helper/README.md) — cleaner helper-function version of the traffic light
- [core_id](extras/core_id/README.md) — print which ESP32 core runs an unpinned task (`xPortGetCoreID`)
- [exact_timing_periodic](extras/exact_timing_periodic/README.md) — fixed-period timing with `vTaskDelayUntil`
- [task_control_suspend_resume](extras/task_control_suspend_resume/README.md) — pause and resume tasks with handles
- [tick_rate_and_ms](extras/tick_rate_and_ms/README.md) — convert ticks back to milliseconds (`pdTICKS_TO_MS`)
- [task_yield_and_delete](extras/task_yield_and_delete/README.md) — cooperative `taskYIELD()` and `vTaskDelete(NULL)`
- [task_state_debug](extras/task_state_debug/README.md) — read live task states with `eTaskGetState()`

## Software Timers (`04_interrupts_and_timers/`) — *compiled, not tested on hardware*

- [01_software_timers](04_interrupts_and_timers/01_software_timers/README.md) — repeating and one-shot FreeRTOS timers

## Projects (`projects/`) — *all compiled, not tested on hardware*

- [01_temperature_alert_system](projects/01_temperature_alert_system/README.md) — DHT11 monitor with LED alerts and mute button *(needs Adafruit DHT sensor library)*
- [02_home_security_alarm_fsm](projects/02_home_security_alarm_fsm/README.md) — 3-state PIR alarm with event logger
- [03_button_interrupt_project](projects/03_button_interrupt_project/README.md) — debounced button interrupt with queue

## Practice & Guides

- [practice_questions/README.md](practice_questions/README.md) — **42** compiled exercises grouped by concept (`01_tasks` → `07_interrupts_and_timers`)
- [FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf) — 71-page study guide
- [FreeRTOS Study Guide (older Markdown edition)](resources/FreeRTOS_Study_Guide.md)
- [ESP32 FreeRTOS Cheat Sheet (PNG)](resources/esp32_freertos_cheat_sheet.png)
- [ESP32 Arduino Cheat Sheet (PNG)](00_foundation/esp32_arduino_cheat_sheet.png)
