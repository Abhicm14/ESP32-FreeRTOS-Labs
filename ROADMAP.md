# Repository Roadmap & Progress Tracker

Full folder layout, **study-guide → folder mapping**, and API checklist aligned with [FreeRTOS 10 Concepts — Study Guide (PDF)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf).

> **Build & Hardware Status:** All tracked sketches compile cleanly with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`). **6 labs passed on `ESP32-D0WD-V3` hardware:** `1a_task_creation` *(external `GPIO 4` LED not tested)*, `2a_context_switch`, `3a_priorities_and_preemption`, `4a_queues`, `5a_semaphores`, and `6a_mutex_race_demo`. Everything else (including `superloop_problem`, `traffic_light_timing`, `traffic_light_helper`, `core_id`, plain `6a_mutexes`, all Intermediate labs, both projects, and practice solutions) is **not tested on hardware**.

*Status key: `✅ HW tested` = passed on `ESP32-D0WD-V3` (Arduino-ESP32 **3.3.12**; "Break it" predictions untested) · `🛠️ Compiled` = compiles with Arduino-ESP32 **3.3.12** (`esp32:esp32:esp32`), not tested on hardware · `⏳ Pending` = in progress · `⬜ Planned` = not yet implemented.*

---

## Guide → Folder Mapping Note
Because beginners should encounter each API **only at its true level**, this repo reorganizes a few labs that appeared under PDF Part 0 (*Foundation*):
- **`00_foundation/`** holds **concept-only** explanations (PDF Concepts 1–4) + a **plain-Arduino** `superloop_problem/` sketch (**zero FreeRTOS APIs**).
- **`01_basic/`** holds `1a` → `traffic_light_timing` → `traffic_light_helper` → `core_id` (`xPortGetCoreID`) → `2a` → `3a` → `4a` → `5a` → `6a` (+ `6a_mutex_race_demo`).
- **`02_intermediate/`** receives **`exact_timing_periodic/`** *(formerly `00_foundation/02c_exact_timing_apis`, renamed to avoid colliding with `2b` numbering)* and **`task_control_suspend_resume/`** *(formerly `00_foundation/03_task_control_suspend_resume`)*. Planned `tick_rate_and_ms` and `task_yield_and_delete` also map here.
- **`03_advanced/`** receives planned `task_state_debug` (`eTaskGetState`) alongside Concepts `1c–6c`.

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
├── 01_basic/                                   # Recommended learner order:
│   ├── 1a_task_creation/                       # ✅ HW tested (GPIO 2 temp copy; ext GPIO 4 untested)
│   ├── traffic_light_timing/                   # 🛠️ Compiled (HW pending — reuses 1a APIs)
│   ├── traffic_light_helper/                   # 🛠️ Compiled (HW pending — helper refactor)
│   ├── core_id/                                # 🛠️ Compiled (HW pending — xPortGetCoreID)
│   ├── 2a_context_switch/                      # ✅ HW tested (both tasks Core 1)
│   ├── 3a_priorities_and_preemption/           # ✅ HW tested (onboard LED blinked)
│   ├── 4a_queues/                              # ✅ HW tested (values in order)
│   ├── 5a_semaphores/                          # ✅ HW tested
│   └── 6a_mutexes/                             # 🛠️ Compiled (HW pending)
│       └── 6a_mutex_race_demo/                 # ✅ HW tested (101118–101184 vs 200000)
├── 02_intermediate/                            # Intermediate control & timing
│   ├── 1b_task_parameters/                     # 🛠️ Compiled (HW pending — pvParameters)
│   ├── 2b_context_switch/                      # 🛠️ Compiled (HW pending — queue block points, Core 1)
│   ├── exact_timing_periodic/                  # 🛠️ Compiled (HW pending — vTaskDelayUntil, tick count)
│   ├── task_control_suspend_resume/            # 🛠️ Compiled (HW pending — vTaskSuspend/Resume)
│   ├── 3b_task_priority_get_set/               # ⏳ Pending (uxTaskPriorityGet, vTaskPrioritySet)
│   ├── 4b_queue_peek_and_waiting/              # ⬜ Planned (xQueuePeek, uxQueueMessagesWaiting)
│   ├── 5b_semaphore_get_count/                 # ⬜ Planned (uxSemaphoreGetCount)
│   ├── 6b_mutex_holder_and_inheritance/        # ⬜ Planned (xSemaphoreGetMutexHolder, inheritance)
│   ├── tick_rate_and_ms/                       # ⬜ Planned (pdTICKS_TO_MS, configTICK_RATE_HZ)
│   └── task_yield_and_delete/                  # ⬜ Planned (taskYIELD, vTaskDelete)
├── 03_advanced/                                # Advanced APIs & diagnostics (Part 3)
│   ├── task_state_debug/                       # ⬜ Planned (eTaskGetState)
│   ├── 1c_pinned_core_and_stack_watermark/     # ⬜ Planned (xTaskCreatePinnedToCore, high-water mark)
│   ├── 2c_interrupts_and_yield_from_isr/       # ⬜ Planned (attachInterrupt, portYIELD_FROM_ISR)
│   ├── 3c_max_priorities_and_starvation/       # ⬜ Planned (configMAX_PRIORITIES, starvation)
│   ├── 4c_queue_advanced_apis/                 # ⬜ Planned (Overwrite, SendToFront, Reset, Static, FromISR)
│   ├── 5c_counting_semaphore_and_isr/          # ⬜ Planned (Counting semaphore, GiveFromISR, Delete)
│   └── 6c_recursive_and_static_mutex/          # ⬜ Planned (Recursive & static mutex, Delete)
├── 04_interrupts_and_timers/                   # Part 6 — Interrupts & Software Timers
│   └── 01_software_timers/                     # ⬜ Planned (xTimerCreate, Start, Stop)
├── practice_questions/                         # Topic-wise practice exercises & solutions
│   ├── README.md                               # Index of practice sets
│   ├── 1a_task_creation/                       # 🛠️ Compiled (6 levels + solutions, HW pending)
│   ├── 2a_context_switch/                      # 🛠️ Compiled (4 levels + solutions, HW pending)
│   ├── 3a_priorities_and_preemption/           # 🛠️ Compiled (4 levels + solutions, HW pending)
│   ├── 4a_queues/                              # 🛠️ Compiled (4 levels + solutions, HW pending)
│   ├── 5a_semaphores/                          # 🛠️ Compiled (4 levels + solutions, HW pending)
│   └── 6a_mutexes/                             # 🛠️ Compiled (4 levels + solutions, HW pending)
└── projects/                                   # Applied multi-task applications
    ├── 01_temperature_alert_system/            # 🛠️ Compiled (HW pending)
    ├── 02_home_security_alarm_fsm/             # 🛠️ Compiled (HW pending)
    └── 03_button_interrupt_project/            # ⬜ Planned (ISR-driven upgrade)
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
| `01_basic/1a_task_creation` | 1a — Tasks | `xTaskCreate`, `vTaskDelay` | ✅ HW tested | Repo `GPIO 4`; LED tested on onboard `GPIO 2` temp copy, ext `GPIO 4` untested · [Practice](practice_questions/1a_task_creation/PRACTICE.md) |
| `01_basic/traffic_light_timing` | 2 & 4 — Timing | `xTaskCreate`, `pdMS_TO_TICKS`, `vTaskDelay` | 🛠️ Compiled | Green (4), Yellow (2), Red (5) — reuses `1a` APIs only |
| `01_basic/traffic_light_helper` | 2 & 4 — Timing | `setTrafficLights(g, y, r)` | 🛠️ Compiled | Helper-function refactor |
| `01_basic/core_id` | 1 — Core Reality | `xPortGetCoreID` | 🛠️ Compiled | Two unpinned tasks; record whichever core your board reports |
| `01_basic/2a_context_switch` | 2a — Context Switch | — *(kernel saves/restores)* | ✅ HW tested | Two tasks with private stack counters (both reported Core 1) · [Practice](practice_questions/2a_context_switch/PRACTICE.md) |
| `01_basic/3a_priorities_and_preemption` | 3a — Priorities & Preemption | `priority`, Core 1 pin | ✅ HW tested | Priority 2 preempts priority 1 (Core 1; onboard LED blinked) · [Practice](practice_questions/3a_priorities_and_preemption/PRACTICE.md) |
| `01_basic/4a_queues` | 4a — Queues | `xQueueCreate`, `xQueueSend`, `xQueueReceive` | ✅ HW tested | Producer/Consumer blocking queue (values arrived in order) · [Practice](practice_questions/4a_queues/PRACTICE.md) |
| `01_basic/5a_semaphores` | 5a — Semaphores | `xSemaphoreCreateBinary`, `Give`, `Take` | ✅ HW tested | Giver/Taker binary semaphore sync · [Practice](practice_questions/5a_semaphores/PRACTICE.md) |
| `01_basic/6a_mutexes` | 6a — Mutexes | `xSemaphoreCreateMutex`, protecting shared data | 🛠️ Compiled | Two worker tasks sharing a counter safely *(not tested on hardware)* · [Practice](practice_questions/6a_mutexes/PRACTICE.md) |
| `01_basic/6a_mutexes/6a_mutex_race_demo` | 6a — Mutexes (failure demo) | `xTaskCreatePinnedToCore`, `xSemaphoreCreateCounting`, Mutex | ✅ HW tested | Dual-core 100k: 5 runs without mutex `101118–101184`; with mutex `200000` |

### Intermediate (`02_intermediate/`)
| Folder | PDF Concept | APIs | Status | Notes |
| :--- | :--- | :--- | :---: | :--- |
| `02_intermediate/1b_task_parameters` | 1b — Tasks | `pvParameters`, `TaskHandle_t` | 🛠️ Compiled | 2 LEDs blinked independently (GPIO 2, 4) |
| `02_intermediate/2b_context_switch` | 2b — Context Switch | Blocking calls as switch points | 🛠️ Compiled | Queue send/receive instant wake (Core 1) |
| `02_intermediate/exact_timing_periodic` | 2 & 4 — Timing / Tick | `vTaskDelayUntil`, `xTaskGetTickCount` | 🛠️ Compiled | Formerly `00_foundation/02c_exact_timing_apis` |
| `02_intermediate/task_control_suspend_resume` | 3 — Scheduler | `vTaskSuspend`, `vTaskResume`, `TaskHandle_t` | 🛠️ Compiled | Formerly `00_foundation/03_task_control_suspend_resume` |
| `02_intermediate/3b_task_priority_get_set` | 3b — Priorities | `uxTaskPriorityGet`, `vTaskPrioritySet`, `xTaskGetCurrentTaskHandle` | ⏳ Pending | Active lab |
| `02_intermediate/4b_queue_peek_and_waiting` | 4b — Queues | `portMAX_DELAY`, `xQueuePeek`, `uxQueueMessagesWaiting` | ⬜ Planned | Non-destructive inspect & queue depth |
| `02_intermediate/5b_semaphore_get_count` | 5b — Semaphores | Timed take, `uxSemaphoreGetCount` | ⬜ Planned | Inspect binary/counting semaphore state |
| `02_intermediate/6b_mutex_holder_and_inheritance` | 6b — Mutexes | `xSemaphoreGetMutexHolder`, priority inheritance | ⬜ Planned | Prevent priority inversion |
| `02_intermediate/tick_rate_and_ms` | 2 & 4 — Timing / Tick | `pdTICKS_TO_MS`, `configTICK_RATE_HZ` | ⬜ Planned | Convert ticks back to ms |
| `02_intermediate/task_yield_and_delete` | 3 — Scheduler | `taskYIELD`, `vTaskDelete` | ⬜ Planned | Cooperative yield & clean delete |

### Advanced (`03_advanced/`)
| Folder | PDF Concept | APIs | Status |
| :--- | :--- | :--- | :---: |
| `03_advanced/task_state_debug` | 3 — Scheduler | `eTaskGetState` | ⬜ Planned |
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
