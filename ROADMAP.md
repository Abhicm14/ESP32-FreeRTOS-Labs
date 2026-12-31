# Repository Roadmap & Progress Tracker

Full folder layout and **Parts 0–7** API checklist matching [FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf).

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **6 labs passed on `ESP32-D0WD-V3` hardware:** `1a_task_creation` *(external `GPIO 4` LED not tested)*, `2a_context_switch`, `3a_priorities_and_preemption`, `4a_queues`, `5a_semaphores`, and `6a_mutex_race_demo`. Everything else (including plain `6a_mutexes`, both projects, and practice solutions) is **not tested on hardware**. Planned labs are tracked below and added as they are implemented.

*Status key: `✅ HW tested` = passed on `ESP32-D0WD-V3` (Arduino-ESP32 **3.3.12**; "Break it" predictions untested) · `🛠️ Compiled` = compiles with Arduino-ESP32 **3.3.12** (`esp32:esp32:esp32`), not tested on hardware · `⏳ Pending` = in progress · `⬜ Planned` = not yet implemented.*

---

## Repository Structure

```text
ESP32-FreeRTOS-Labs/
├── README.md                                   # Quick start (Start here: Lab 1a)
├── ROADMAP.md                                  # This file — full tree & API tracker
├── PDF_AUDIT.md                                # Study guide technical audit
├── .gitignore
├── resources/
│   └── FreeRTOS_10_Concepts_Study_Guide.pdf    # 71-page Level-wise FreeRTOS Study Guide (Parts 0–7)
├── docs/
│   └── FreeRTOS_Study_Guide.md                 # Earlier Markdown edition (10-concept order)
├── 00_foundation/                              # Part 0 — Foundation (Concepts 1–4)
│   ├── 01_core_id/                             # ⬜ Planned (Concept 1 — Single-Core Reality)
│   ├── 02_traffic_light_timing/                # 🛠️ Compiled (HW pending) (Concept 2/4 — Non-Blocking Timing)
│   ├── 02b_traffic_light_helper/               # 🛠️ Compiled (HW pending) (Concept 2/4 — helper function version)
│   ├── 02c_exact_timing_apis/                  # 🛠️ Compiled (HW pending) (Concept 2/4 — vTaskDelayUntil, tick count)
│   ├── 02d_tick_rate_and_ms/                   # ⬜ Planned (Concept 2/4 — pdTICKS_TO_MS, configTICK_RATE_HZ)
│   ├── 03_task_control_suspend_resume/         # 🛠️ Compiled (HW pending) (Concept 3 — Scheduler control)
│   ├── 03b_task_yield_and_delete/              # ⬜ Planned (Concept 3 — taskYIELD, vTaskDelete)
│   └── 03c_task_state_debug/                   # ⬜ Planned (Concept 3 — eTaskGetState)
├── 01_basic/                                   # Part 1 — Basic (Concepts 1a–6a)
│   ├── 1a_task_creation/                       # ✅ HW tested (GPIO 2 temp copy; ext GPIO 4 untested) (xTaskCreate, vTaskDelay)
│   ├── 2a_context_switch/                      # ✅ HW tested (both tasks Core 1) (2 tasks, private stack counters, Core 1)
│   ├── 3a_priorities_and_preemption/           # ✅ HW tested (onboard LED blinked) (prio 2 preempts prio 1 on Core 1)
│   ├── 4a_queues/                              # ✅ HW tested (values in order) (xQueueCreate, Send, Receive)
│   ├── 5a_semaphores/                          # ✅ HW tested (Binary semaphore Give/Take)
│   └── 6a_mutexes/                             # 🛠️ Compiled (HW pending) (Mutex protecting shared data)
│       └── 6a_mutex_race_demo/                 # ✅ HW tested (101118–101184 vs 200000) (Dual-core 100k race: with vs without mutex)
├── 02_intermediate/                            # Part 2 — Intermediate (Concepts 1b–6b)
│   ├── 1b_task_parameters/                     # 🛠️ Compiled (HW pending) (Reusing 1 task via pvParameters)
│   ├── 2b_context_switch/                      # 🛠️ Compiled (HW pending) (queue block points + instant wake, Core 1)
│   ├── 3b_task_priority_get_set/               # ⏳ Current pending (uxTaskPriorityGet, vTaskPrioritySet)
│   ├── 4b_queue_peek_and_waiting/              # ⬜ Planned (xQueuePeek, uxQueueMessagesWaiting)
│   ├── 5b_semaphore_get_count/                 # ⬜ Planned (uxSemaphoreGetCount)
│   └── 6b_mutex_holder_and_inheritance/        # ⬜ Planned (xSemaphoreGetMutexHolder, inheritance)
├── 03_advanced/                                # Part 3 — Advanced (Concepts 1c–6c)
│   ├── 1c_pinned_core_and_stack_watermark/     # ⬜ Planned (xTaskCreatePinnedToCore, high-water mark)
│   ├── 2c_interrupts_and_yield_from_isr/       # ⬜ Planned (attachInterrupt, portYIELD_FROM_ISR)
│   ├── 3c_max_priorities_and_starvation/       # ⬜ Planned (configMAX_PRIORITIES, starvation)
│   ├── 4c_queue_advanced_apis/                 # ⬜ Planned (Overwrite, SendToFront, Reset, Static, FromISR)
│   ├── 5c_counting_semaphore_and_isr/          # ⬜ Planned (Counting semaphore, GiveFromISR, Delete)
│   └── 6c_recursive_and_static_mutex/          # ⬜ Planned (Recursive & static mutex, Delete)
├── 04_interrupts_and_timers/                   # Part 6 — Interrupts & Software Timers
│   └── 01_software_timers/                     # ⬜ Planned (xTimerCreate, Start, Stop)
└── projects/                                   # Applied multi-task applications
    ├── 01_temperature_alert_system/            # 🛠️ Compiled (HW pending) (DHT11 + Queue + Binary Sem + Mutex + vTaskDelayUntil)
    ├── 02_home_security_alarm_fsm/             # 🛠️ Compiled (HW pending) (PIR + FSM + Queue + Binary Sem + Mutex)
    └── 03_button_interrupt_project/            # ⬜ Planned (ISR-driven upgrade replacing polling)
```

---

## Learning Progress & API Tracker

### Part 0 — Foundation (Concepts 1–4)
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `00_foundation/01_core_id` | 1 — Single-Core Reality | `xPortGetCoreID` | ⬜ Planned | Inspect which ESP32 core runs each task |
| `00_foundation/02_traffic_light_timing` | 2 & 4 — Timing / Tick | `pdMS_TO_TICKS`, `vTaskDelay` | 🛠️ Compiled | Green (4), Yellow (2), Red (5) |
| `00_foundation/02b_traffic_light_helper` | 2 & 4 — Timing / Tick | `setTrafficLights(g, y, r)` | 🛠️ Compiled | Refactored helper function version |
| `00_foundation/02c_exact_timing_apis` | 2 & 4 — Timing / Tick | `vTaskDelayUntil`, `xTaskGetTickCount` | 🛠️ Compiled | Fixed-period wake-up without drift |
| `00_foundation/02d_tick_rate_and_ms` | 2 & 4 — Timing / Tick | `pdTICKS_TO_MS`, `configTICK_RATE_HZ` | ⬜ Planned | Convert ticks back to ms |
| `00_foundation/03_task_control_suspend_resume` | 3 — Scheduler | `vTaskSuspend`, `vTaskResume`, `TaskHandle_t` | 🛠️ Compiled | Control task pauses/resumes logger |
| `00_foundation/03b_task_yield_and_delete` | 3 — Scheduler | `taskYIELD`, `vTaskDelete` | ⬜ Planned | Cooperative yield & clean delete |
| `00_foundation/03c_task_state_debug` | 3 — Scheduler | `eTaskGetState` | ⬜ Planned | Print task states for debugging |

### Part 1 — Basic (Concepts 1a–6a)
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `01_basic/1a_task_creation` | 1a — Tasks | `xTaskCreate`, `vTaskDelay` | ✅ HW tested | LED blink task (repo `GPIO 4`; tested on onboard `GPIO 2` temp copy, ext `GPIO 4` untested) |
| `01_basic/2a_context_switch` | 2a — Context Switch | — *(kernel saves/restores)* | ✅ HW tested | Two tasks with private stack counters (both reported Core 1) |
| `01_basic/3a_priorities_and_preemption` | 3a — Priorities & Preemption | `priority`, Core 1 pin | ✅ HW tested | Priority 2 preempts priority 1 (Core 1; onboard LED blinked) |
| `01_basic/4a_queues` | 4a — Queues | `xQueueCreate`, `xQueueSend`, `xQueueReceive` | ✅ HW tested | Producer/Consumer blocking queue (values arrived in order) |
| `01_basic/5a_semaphores` | 5a — Semaphores | `xSemaphoreCreateBinary`, `Give`, `Take` | ✅ HW tested | Giver/Taker binary semaphore sync |
| `01_basic/6a_mutexes` | 6a — Mutexes | `xSemaphoreCreateMutex`, protecting shared data | 🛠️ Compiled | Two worker tasks sharing a counter safely *(not tested on hardware)* |
| `01_basic/6a_mutexes/6a_mutex_race_demo` | 6a — Mutexes (failure demo) | `xTaskCreatePinnedToCore`, `xSemaphoreCreateCounting`, Mutex | ✅ HW tested | Dual-core 100k: 5 runs without mutex `101118–101184`; with mutex `200000` |

### Part 2 — Intermediate (Concepts 1b–6b)
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `02_intermediate/1b_task_parameters` | 1b — Tasks | `pvParameters`, `TaskHandle_t` | 🛠️ Compiled | 2 LEDs blinked independently (GPIO 2, 4) |
| `02_intermediate/2b_context_switch` | 2b — Context Switch | Blocking calls as switch points | 🛠️ Compiled | Queue send/receive instant wake (Core 1) |
| `02_intermediate/3b_task_priority_get_set` | 3b — Priorities | `uxTaskPriorityGet`, `vTaskPrioritySet`, `xTaskGetCurrentTaskHandle` | ⏳ Pending | Current active lab |
| `02_intermediate/4b_queue_peek_and_waiting` | 4b — Queues | `portMAX_DELAY`, `xQueuePeek`, `uxQueueMessagesWaiting` | ⬜ Planned | Non-destructive inspect & queue depth |
| `02_intermediate/5b_semaphore_get_count` | 5b — Semaphores | Timed take, `uxSemaphoreGetCount` | ⬜ Planned | Inspect binary/counting semaphore state |
| `02_intermediate/6b_mutex_holder_and_inheritance` | 6b — Mutexes | `xSemaphoreGetMutexHolder`, priority inheritance | ⬜ Planned | Prevent priority inversion |

### Part 3 — Advanced (Concepts 1c–6c)
| Folder | PDF Concept | APIs | Status |
| :--- | :--- | :--- | :---: |
| `03_advanced/1c_pinned_core_and_stack_watermark` | 1c — Tasks | `xTaskCreatePinnedToCore`, `uxTaskGetStackHighWaterMark` | ⬜ Planned |
| `03_advanced/2c_interrupts_and_yield_from_isr` | 2c — Context Switch | `attachInterrupt`, `portYIELD_FROM_ISR` | ⬜ Planned |
| `03_advanced/3c_max_priorities_and_starvation` | 3c — Priorities | `configMAX_PRIORITIES`, starvation demo | ⬜ Planned |
| `03_advanced/4c_queue_advanced_apis` | 4c — Queues | `xQueueOverwrite`, `xQueueSendToFront`, `xQueueReset`, `vQueueDelete`, `xQueueCreateStatic`, `xQueueSendFromISR`, `xQueueReceiveFromISR` | ⬜ Planned |
| `03_advanced/5c_counting_semaphore_and_isr` | 5c — Semaphores | `xSemaphoreCreateCounting`, `xSemaphoreGiveFromISR`, `vSemaphoreDelete` | ⬜ Planned |
| `03_advanced/6c_recursive_and_static_mutex` | 6c — Mutexes | `xSemaphoreCreateRecursiveMutex`, `TakeRecursive`/`GiveRecursive`, `xSemaphoreCreateMutexStatic`, `vSemaphoreDelete` | ⬜ Planned |

### Part 6 — Interrupts & Software Timers
| Folder | PDF Topic | APIs | Status |
| :--- | :--- | :--- | :---: |
| `04_interrupts_and_timers/01_software_timers` | Software Timers | `xTimerCreate`, `xTimerStart`, `xTimerStop`, `xTimerReset`, `xTimerChangePeriod` | ⬜ Planned |

### Applied Projects
| Folder | Description | FreeRTOS Primitives | Status |
| :--- | :--- | :--- | :---: |
| `projects/01_temperature_alert_system` | DHT11 temperature monitor with fast/slow LED alerts & mute button | `Queue`, `Binary Semaphore`, `Mutex`, `vTaskDelayUntil` | 🛠️ Compiled |
| `projects/02_home_security_alarm_fsm` | 3-state (DISARMED / ARMED / TRIGGERED) PIR alarm with event logger | `FSM`, `Queue`, `Binary Semaphore`, `Mutex` | 🛠️ Compiled |
| `projects/03_button_interrupt_project` | Hardware interrupt-driven button replacing polling | `attachInterrupt`, `FromISR`, `portYIELD_FROM_ISR` | ⬜ Planned |

---

## How to Run Any Lab

1. Open the folder's `.ino` file in **Arduino IDE 2.x** (folder name matches `.ino` filename).
2. Select board **ESP32 Dev Module** (install `esp32` by Espressif Systems via Boards Manager).
3. For `projects/01_temperature_alert_system`, install the **DHT sensor library** by Adafruit.
4. Set Serial Monitor baud rate to **`115200`**.
