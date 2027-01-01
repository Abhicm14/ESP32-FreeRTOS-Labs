# Repository Roadmap & Progress Tracker

Full folder layout, **study-guide → folder mapping**, and API checklist aligned with [FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf).

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **6 labs passed on `ESP32-D0WD-V3` hardware:** `1a_task_creation` *(external `GPIO 4` LED not tested)*, `2a_context_switch`, `3a_priorities_and_preemption`, `4a_queues`, `5a_semaphores`, and `6a_mutex_race_demo`. Everything else — including all Intermediate, Advanced, Timer labs, all 3 projects, and all 42 practice solutions — is **Compiled only (not tested on hardware)**.

*Status key: `✅ HW tested` = passed on `ESP32-D0WD-V3` (Arduino-ESP32 **3.3.12**; "Break it" predictions untested) · `🛠️ Compiled` = compiles with Arduino-ESP32 **3.3.12** (`esp32:esp32:esp32`), not tested on hardware.*

---

## Guide → Folder Mapping Note
- **`00_foundation/`** holds **concept-only** explanations (PDF Concepts 1–4) + plain-Arduino `superloop_problem/` (**zero FreeRTOS APIs**).
- **`01_basic/`** holds `1a` → `traffic_light_timing` → `traffic_light_helper` → `core_id` (`xPortGetCoreID`) → `2a` → `3a` → `4a` → `5a` → `6a` (+ `6a_mutex_race_demo`).
- **`02_intermediate/`** holds `1b`, `2b`, `exact_timing_periodic` *(formerly `00_foundation/02c_exact_timing_apis`)*, `task_control_suspend_resume` *(formerly `00_foundation/03_task_control_suspend_resume`)*, `tick_rate_and_ms`, `task_yield_and_delete`, `3b`, `4b`, `5b`, `6b`.
- **`03_advanced/`** holds `task_state_debug` (`eTaskGetState`) + `1c–6c`.
- **`04_interrupts_and_timers/`** holds `01_software_timers`.
- **`practice_questions/`** is organized by concept (`01_tasks` → `07_interrupts_and_timers`), ordered `a → b → c` inside each `PRACTICE.md` (**42** compiled solutions).

---

## Repository Structure

```text
ESP32-FreeRTOS-Labs/
├── README.md                                   # Quick start (Start here: 00_foundation)
├── ROADMAP.md                                  # This file — full tree & API tracker
├── LICENSE                                     # MIT License
├── .gitignore
├── resources/
│   ├── FreeRTOS_10_Concepts_Study_Guide.pdf    # 71-page Level-wise FreeRTOS Study Guide (Parts 0–7)
│   ├── FreeRTOS_Study_Guide.md                 # Earlier Markdown edition (10-concept order)
│   └── esp32_freertos_cheat_sheet.png          # One-page ESP32 FreeRTOS API cheat sheet
├── 00_foundation/                              # Concept-only intro (ZERO FreeRTOS APIs!)
│   ├── README.md                               # PDF Concepts 1–4 mental model
│   ├── esp32_arduino_cheat_sheet.png           # One-page ESP32 Arduino & pinout cheat sheet
│   └── superloop_problem/                      # 🛠️ Compiled (plain Arduino, zero FreeRTOS)
├── 01_basic/                                   # Follow top to bottom:
│   ├── 1a_task_creation/                       # ✅ HW tested (GPIO 2 temp copy; ext GPIO 4 untested)
│   ├── traffic_light_timing/                   # 🛠️ Compiled
│   ├── traffic_light_helper/                   # 🛠️ Compiled
│   ├── core_id/                                # 🛠️ Compiled (xPortGetCoreID)
│   ├── 2a_context_switch/                      # ✅ HW tested (both tasks Core 1)
│   ├── 3a_priorities_and_preemption/           # ✅ HW tested (onboard LED blinked)
│   ├── 4a_queues/                              # ✅ HW tested (values in order)
│   ├── 5a_semaphores/                          # ✅ HW tested
│   └── 6a_mutexes/                             # 🛠️ Compiled
│       └── 6a_mutex_race_demo/                 # ✅ HW tested (101118–101184 vs 200000)
├── 02_intermediate/                            # All implemented & compiled:
│   ├── 1b_task_parameters/                     # 🛠️ Compiled (pvParameters, 2048 B stacks)
│   ├── 2b_context_switch/                      # 🛠️ Compiled (queue block points, Core 1)
│   ├── exact_timing_periodic/                  # 🛠️ Compiled (vTaskDelayUntil, tick count)
│   ├── task_control_suspend_resume/            # 🛠️ Compiled (vTaskSuspend/Resume)
│   ├── tick_rate_and_ms/                       # 🛠️ Compiled (pdTICKS_TO_MS, configTICK_RATE_HZ)
│   ├── task_yield_and_delete/                  # 🛠️ Compiled (taskYIELD, vTaskDelete)
│   ├── 3b_task_priority_get_set/               # 🛠️ Compiled (uxTaskPriorityGet, vTaskPrioritySet)
│   ├── 4b_queue_peek_and_waiting/              # 🛠️ Compiled (xQueuePeek, uxQueueMessagesWaiting)
│   ├── 5b_semaphore_get_count/                 # 🛠️ Compiled (timed take, uxSemaphoreGetCount)
│   └── 6b_mutex_holder_and_inheritance/        # 🛠️ Compiled (xSemaphoreGetMutexHolder, inheritance)
├── 03_advanced/                                # All implemented & compiled:
│   ├── task_state_debug/                       # 🛠️ Compiled (eTaskGetState)
│   ├── 1c_pinned_core_and_stack_watermark/     # 🛠️ Compiled (Core pin + watermark bytes)
│   ├── 2c_interrupts_and_yield_from_isr/       # 🛠️ Compiled (attachInterrupt, portYIELD_FROM_ISR)
│   ├── 3c_max_priorities_and_starvation/       # 🛠️ Compiled (configMAX_PRIORITIES, starvation)
│   ├── 4c_queue_advanced_apis/                 # 🛠️ Compiled (Static, Overwrite, SendToFront, Reset, Delete)
│   ├── 5c_counting_semaphore_and_isr/          # 🛠️ Compiled (Counting sem, GiveFromISR)
│   └── 6c_recursive_and_static_mutex/          # 🛠️ Compiled (Recursive & static mutex, Delete)
├── 04_interrupts_and_timers/                   # Part 6 — Interrupts & Software Timers
│   └── 01_software_timers/                     # 🛠️ Compiled (Create, Start, Stop, Reset, ChangePeriod)
├── practice_questions/                         # Concept-ordered exercises + 42 compiled solutions
│   ├── README.md                               # Index
│   ├── 01_tasks/                               # 🛠️ Compiled (10 solutions: 1a, time, control, 1b, 1c)
│   ├── 02_context_switch/                      # 🛠️ Compiled (6 solutions: 2a, 2b, 2c)
│   ├── 03_priorities/                          # 🛠️ Compiled (6 solutions: 3a, 3b, 3c)
│   ├── 04_queues/                              # 🛠️ Compiled (6 solutions: 4a, 4b, 4c)
│   ├── 05_semaphores/                          # 🛠️ Compiled (6 solutions: 5a, 5b, 5c)
│   ├── 06_mutexes/                             # 🛠️ Compiled (6 solutions: 6a, 6b, 6c)
│   └── 07_interrupts_and_timers/               # 🛠️ Compiled (2 solutions: timers + FromISR)
└── projects/                                   # Applied multi-task applications
    ├── 01_temperature_alert_system/            # 🛠️ Compiled
    ├── 02_home_security_alarm_fsm/             # 🛠️ Compiled
    └── 03_button_interrupt_project/            # 🛠️ Compiled (debounced ISR + Queue + Yield)
```

---

## Learning Progress & API Tracker

### Foundation — Zero FreeRTOS APIs (`00_foundation/`)
| Item | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `00_foundation/README.md` | Concepts 1–4 (Part 0) | — *(none)* | — | Concept-only primer + ESP32 Arduino cheat sheet |
| `00_foundation/superloop_problem` | Concept 1 — Single-Core Reality | — *(plain Arduino)* | 🛠️ Compiled | Shows `delay(3000)` blocking Job B |

### Basic (`01_basic/`) — Follow Top to Bottom
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `01_basic/1a_task_creation` | 1a — Tasks | `xTaskCreate`, `vTaskDelay` | ✅ HW tested | Repo `GPIO 4`; LED tested on onboard `GPIO 2` temp copy, ext `GPIO 4` untested · [Practice](practice_questions/01_tasks/PRACTICE.md) |
| `01_basic/traffic_light_timing` | 2 & 4 — Timing | `xTaskCreate`, `pdMS_TO_TICKS`, `vTaskDelay` | 🛠️ Compiled | Green (4), Yellow (2), Red (5) — 2048 B stack |
| `01_basic/traffic_light_helper` | 2 & 4 — Timing | `setTrafficLights(g, y, r)` | 🛠️ Compiled | Helper-function refactor — 2048 B stack |
| `01_basic/core_id` | 1 — Core Reality | `xPortGetCoreID` | 🛠️ Compiled | Two unpinned tasks; record whichever core your board reports |
| `01_basic/2a_context_switch` | 2a — Context Switch | — *(kernel saves/restores)* | ✅ HW tested | Two tasks with private stack counters (both reported Core 1) · [Practice](practice_questions/02_context_switch/PRACTICE.md) |
| `01_basic/3a_priorities_and_preemption` | 3a — Priorities & Preemption | `priority`, Core 1 pin | ✅ HW tested | Priority 2 preempts priority 1 (Core 1; onboard LED blinked) · [Practice](practice_questions/03_priorities/PRACTICE.md) |
| `01_basic/4a_queues` | 4a — Queues | `xQueueCreate`, `xQueueSend`, `xQueueReceive` | ✅ HW tested | Producer/Consumer blocking queue (values arrived in order) · [Practice](practice_questions/04_queues/PRACTICE.md) |
| `01_basic/5a_semaphores` | 5a — Semaphores | `xSemaphoreCreateBinary`, `Give`, `Take` | ✅ HW tested | Giver/Taker binary semaphore sync · [Practice](practice_questions/05_semaphores/PRACTICE.md) |
| `01_basic/6a_mutexes` | 6a — Mutexes | `xSemaphoreCreateMutex`, protecting shared data | 🛠️ Compiled | Two worker tasks sharing a counter safely · [Practice](practice_questions/06_mutexes/PRACTICE.md) |
| `01_basic/6a_mutexes/6a_mutex_race_demo` | 6a — Mutexes (failure demo) | `xTaskCreatePinnedToCore`, `xSemaphoreCreateCounting`, Mutex | ✅ HW tested | Dual-core 100k: 5 runs without mutex `101118–101184`; with mutex `200000` |

### Intermediate (`02_intermediate/`)
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `02_intermediate/1b_task_parameters` | 1b — Tasks | `pvParameters`, `TaskHandle_t` | 🛠️ Compiled | 2 LEDs blinked independently (GPIO 2, 4; 2048 B stacks) |
| `02_intermediate/2b_context_switch` | 2b — Context Switch | Blocking calls as switch points | 🛠️ Compiled | Queue send/receive instant wake (Core 1) |
| `02_intermediate/exact_timing_periodic` | 2 & 4 — Timing / Tick | `vTaskDelayUntil`, `xTaskGetTickCount` | 🛠️ Compiled | Fixed-period scheduling without drift |
| `02_intermediate/task_control_suspend_resume` | 3 — Scheduler | `vTaskSuspend`, `vTaskResume`, `TaskHandle_t` | 🛠️ Compiled | Control task pauses/resumes logger |
| `02_intermediate/tick_rate_and_ms` | 2 & 4 — Timing / Tick | `pdTICKS_TO_MS`, `configTICK_RATE_HZ` | 🛠️ Compiled | Convert ticks back to ms |
| `02_intermediate/task_yield_and_delete` | 3 — Scheduler | `taskYIELD`, `vTaskDelete` | 🛠️ Compiled | Cooperative yield & clean self-delete |
| `02_intermediate/3b_task_priority_get_set` | 3b — Priorities | `uxTaskPriorityGet`, `vTaskPrioritySet`, `xTaskGetCurrentTaskHandle` | 🛠️ Compiled | Raise task priority at runtime |
| `02_intermediate/4b_queue_peek_and_waiting` | 4b — Queues | `xQueuePeek`, `uxQueueMessagesWaiting` | 🛠️ Compiled | Non-destructive inspect & queue depth |
| `02_intermediate/5b_semaphore_get_count` | 5b — Semaphores | Timed take, `uxSemaphoreGetCount` | 🛠️ Compiled | Detect timeout & inspect token count |
| `02_intermediate/6b_mutex_holder_and_inheritance` | 6b — Mutexes | `xSemaphoreGetMutexHolder`, priority inheritance | 🛠️ Compiled | Verify holder & temporary priority boost |

### Advanced (`03_advanced/`)
| Folder | PDF Concept | APIs | Status |
| :--- | :--- | :--- | :---: |
| `03_advanced/task_state_debug` | 3 — Scheduler | `eTaskGetState` | 🛠️ Compiled |
| `03_advanced/1c_pinned_core_and_stack_watermark` | 1c — Tasks | `xTaskCreatePinnedToCore`, `uxTaskGetStackHighWaterMark` | 🛠️ Compiled |
| `03_advanced/2c_interrupts_and_yield_from_isr` | 2c — Context Switch | `attachInterrupt`, `xSemaphoreGiveFromISR`, `portYIELD_FROM_ISR` | 🛠️ Compiled |
| `03_advanced/3c_max_priorities_and_starvation` | 3c — Priorities | `configMAX_PRIORITIES`, starvation demo (Core 1) | 🛠️ Compiled |
| `03_advanced/4c_queue_advanced_apis` | 4c — Queues | `xQueueOverwrite`, `xQueueSendToFront`, `xQueueReset`, `vQueueDelete`, `xQueueCreateStatic` | 🛠️ Compiled |
| `03_advanced/5c_counting_semaphore_and_isr` | 5c — Semaphores | `xSemaphoreCreateCounting`, `xSemaphoreGiveFromISR`, `vSemaphoreDelete` | 🛠️ Compiled |
| `03_advanced/6c_recursive_and_static_mutex` | 6c — Mutexes | `xSemaphoreCreateRecursiveMutex`, `TakeRecursive`/`GiveRecursive`, `xSemaphoreCreateMutexStatic`, `vSemaphoreDelete` | 🛠️ Compiled |

### Part 6 — Interrupts & Software Timers
| Folder | PDF Topic | APIs | Status |
| :--- | :--- | :--- | :---: |
| `04_interrupts_and_timers/01_software_timers` | Software Timers | `xTimerCreate`, `xTimerStart`, `xTimerStop`, `xTimerReset`, `xTimerChangePeriod` | 🛠️ Compiled |

### Applied Projects
| Folder | Description | FreeRTOS Primitives | Status |
| :--- | :--- | :--- | :---: |
| `projects/01_temperature_alert_system` | DHT11 temperature monitor with fast/slow LED alerts & mute button | `Queue`, `Binary Semaphore`, `Mutex`, `vTaskDelayUntil` | 🛠️ Compiled |
| `projects/02_home_security_alarm_fsm` | 3-state (DISARMED / ARMED / TRIGGERED) PIR alarm with event logger | `FSM`, `Queue`, `Binary Semaphore`, `Mutex` | 🛠️ Compiled |
| `projects/03_button_interrupt_project` | Hardware interrupt-driven debounced button replacing polling | `attachInterrupt`, `xQueueSendFromISR`, `portYIELD_FROM_ISR` | 🛠️ Compiled |

---

## How to Run Any Lab

1. Open the folder's `.ino` file in **Arduino IDE 2.x** (folder name matches `.ino` filename).
2. Select board **ESP32 Dev Module** (install `esp32` by Espressif Systems via Boards Manager).
3. For `projects/01_temperature_alert_system`, install the **DHT sensor library** by Adafruit.
4. Set Serial Monitor baud rate to **`115200`**.
