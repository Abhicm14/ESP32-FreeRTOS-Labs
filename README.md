# ESP32 FreeRTOS Labs — Hands-On Learning Guide

A structured, **non-repetitive** FreeRTOS learning repository on **ESP32 (Arduino framework)** following a clear **Basic → Intermediate → Advanced → Projects** progression.

Built to serve both as my personal firmware learning log and as a practical reference guide for anyone learning FreeRTOS on ESP32.

> **Hardware Note:** Labs are designed for **ESP32-DevKitC (WROOM-32)** using Arduino-ESP32 FreeRTOS. Planned Intermediate and Advanced labs are tracked below and added here as each one is completed and verified.

> **Study Guide PDF:** [FreeRTOS 10 Concepts — Study Guide (Level-wise Edition)](resources/FreeRTOS_10_Concepts_Study_Guide.pdf) (67-page printable PDF covering Foundation → Basic → Intermediate → Advanced, Appendix A, Complete API Index, Interrupts & Software Timers, and a Final Cheat Sheet).

---

## Repository Structure

```text
ESP32-FreeRTOS-Labs/
├── README.md                                   # Roadmap, API checklist & progress tracker
├── .gitignore
├── docs/
│   └── FreeRTOS_Study_Guide.md                 # 10-concept study guide (Revision -> Basic -> Intermediate -> Advanced)
├── resources/
│   └── FreeRTOS_10_Concepts_Study_Guide.pdf    # 67-page Level-wise FreeRTOS Study Guide (PDF)
├── 01_basic/                                   # Core FreeRTOS building blocks (1 focused lab per concept)
│   ├── 01_task_creation/                       # ✅ Complete
│   ├── 02_task_parameters/                     # ✅ Complete
│   ├── 03_traffic_light_timing/                # ✅ Complete
│   ├── 03b_traffic_light_helper/               # ✅ Complete (helper function version)
│   ├── 04_queues/                              # ✅ Complete
│   ├── 05_semaphores/                            # ✅ Complete
│   └── 06_mutexes/                               # ✅ Complete
├── 02_intermediate/                            # Deterministic timing, task control & inspection APIs
│   ├── 01_exact_timing_apis/                   # ✅ Complete
│   ├── 02_task_control_suspend_resume/         # ✅ Complete
│   ├── 03_task_priority_get_set/               # ⏳ Current pending
│   ├── 04_task_yield_and_delete/               # ⬜ Planned
│   ├── 05_queue_peek_and_waiting/              # ⬜ Planned
│   ├── 06_semaphore_get_count/                 # ⬜ Planned
│   └── 07_mutex_holder_and_inheritance/        # ⬜ Planned
├── 03_advanced/                                # ⬜ Planned (dual-core, ISRs, stack proof & advanced RTOS primitives)
│   ├── 01_core_id/                             # ⬜ Planned
│   ├── 02_tick_rate_and_ms/                    # ⬜ Planned
│   ├── 03_task_state_debug/                    # ⬜ Planned
│   ├── 04_pinned_core_and_stack_watermark/     # ⬜ Planned
│   ├── 05_interrupts_and_yield_from_isr/       # ⬜ Planned
│   ├── 06_max_priorities_and_starvation/       # ⬜ Planned
│   ├── 07_queue_advanced_apis/                 # ⬜ Planned
│   ├── 08_counting_semaphore_and_isr/          # ⬜ Planned
│   ├── 09_recursive_and_static_mutex/          # ⬜ Planned
│   └── 10_software_timers/                     # ⬜ Planned
└── projects/                                   # Complete multi-task applications
    ├── 01_temperature_alert_system/            # ✅ Complete (DHT11 + Queue + Binary Sem + Mutex + vTaskDelayUntil)
    ├── 02_home_security_alarm_fsm/             # ✅ Complete (PIR + FSM + Queue + Binary Sem + Mutex)
    └── 03_button_interrupt_project/            # ⬜ Planned (ISR-driven upgrade replacing polling)
```

---

## Learning Progress & API Tracker

### Basic (Foundations)
| Folder | Concept / APIs | Status | Notes |
| :--- | :--- | :---: | :--- |
| `01_basic/01_task_creation` | `xTaskCreate`, `vTaskDelay` | ✅ Done | LED blink task (GPIO 4) |
| `01_basic/02_task_parameters` | Reusing 1 task function via `pvParameters` | ✅ Done | 2 LEDs blinked independently (GPIO 2, 4) |
| `01_basic/03_traffic_light_timing` | Non-blocking multi-LED sequence (`vTaskDelay`) | ✅ Done | Green (4), Yellow (2), Red (5) |
| `01_basic/03b_traffic_light_helper` | Traffic light task using 3-arg helper function | ✅ Done | `setTrafficLights(green, yellow, red)` |
| `01_basic/04_queues` | `xQueueCreate`, `xQueueSend`, `xQueueReceive` | ✅ Done | Producer/Consumer blocking queue |
| `01_basic/05_semaphores` | `xSemaphoreCreateBinary`, `Give`, `Take` | ✅ Done | Giver/Taker binary semaphore sync |
| `01_basic/06_mutexes` | `xSemaphoreCreateMutex`, protecting shared data | ✅ Done | Two worker tasks sharing a counter safely |

### Intermediate
| Folder | Concept / APIs | Status | Notes |
| :--- | :--- | :---: | :--- |
| `02_intermediate/01_exact_timing_apis` | `vTaskDelayUntil`, `xTaskGetTickCount` | ✅ Done | Fixed-period wake-up without drift |
| `02_intermediate/02_task_control_suspend_resume` | `vTaskSuspend`, `vTaskResume`, `TaskHandle_t` | ✅ Done | Control task pauses/resumes logger |
| `02_intermediate/03_task_priority_get_set` | `uxTaskPriorityGet`, `vTaskPrioritySet` | ⏳ Pending | Current active task |
| `02_intermediate/04_task_yield_and_delete` | `taskYIELD`, `vTaskDelete` | ⬜ Planned | Cooperative yield & clean self/other delete |
| `02_intermediate/05_queue_peek_and_waiting` | `xQueuePeek`, `uxQueueMessagesWaiting` | ⬜ Planned | Non-destructive inspect & queue depth |
| `02_intermediate/06_semaphore_get_count` | `uxSemaphoreGetCount` | ⬜ Planned | Inspect binary/counting semaphore state |
| `02_intermediate/07_mutex_holder_and_inheritance` | `xSemaphoreGetMutexHolder`, priority inheritance | ⬜ Planned | Prevent priority inversion |

### Advanced
| Folder | Concept / APIs | Status |
| :--- | :--- | :---: |
| `03_advanced/01_core_id` | `xPortGetCoreID` | ⬜ Planned |
| `03_advanced/02_tick_rate_and_ms` | `pdTICKS_TO_MS`, `configTICK_RATE_HZ` | ⬜ Planned |
| `03_advanced/03_task_state_debug` | `eTaskGetState` | ⬜ Planned |
| `03_advanced/04_pinned_core_and_stack_watermark` | `xTaskCreatePinnedToCore`, `uxTaskGetStackHighWaterMark` | ⬜ Planned |
| `03_advanced/05_interrupts_and_yield_from_isr` | `attachInterrupt`, `portYIELD_FROM_ISR` | ⬜ Planned |
| `03_advanced/06_max_priorities_and_starvation` | `configMAX_PRIORITIES`, starvation demo | ⬜ Planned |
| `03_advanced/07_queue_advanced_apis` | `xQueueOverwrite`, `xQueueSendToFront`, `xQueueReset`, `vQueueDelete`, `xQueueCreateStatic`, `xQueueSendFromISR`, `xQueueReceiveFromISR` | ⬜ Planned |
| `03_advanced/08_counting_semaphore_and_isr` | `xSemaphoreCreateCounting`, `xSemaphoreGiveFromISR`, `vSemaphoreDelete` | ⬜ Planned |
| `03_advanced/09_recursive_and_static_mutex` | `xSemaphoreCreateRecursiveMutex`, `TakeRecursive`/`GiveRecursive`, static mutex, `vSemaphoreDelete` | ⬜ Planned |
| `03_advanced/10_software_timers` | `xTimerCreate`, `xTimerStart`, `xTimerStop` | ⬜ Planned |

### Applied Projects
| Folder | Description | FreeRTOS Primitives | Status |
| :--- | :--- | :--- | :---: |
| `projects/01_temperature_alert_system` | DHT11 temperature monitor with fast/slow LED alerts & mute button | `Queue`, `Binary Semaphore`, `Mutex`, `vTaskDelayUntil` | ✅ Done |
| `projects/02_home_security_alarm_fsm` | 3-state (DISARMED / ARMED / TRIGGERED) PIR alarm with event logger | `FSM`, `Queue`, `Binary Semaphore`, `Mutex` | ✅ Done |
| `projects/03_button_interrupt_project` | Hardware interrupt-driven button replacing polling | `attachInterrupt`, `FromISR`, `portYIELD_FROM_ISR` | ⬜ Planned |

---

## How to Run Any Lab

1. Open the folder's `.ino` file in **Arduino IDE 2.x** (folder name matches `.ino` filename).
2. Select board **ESP32 Dev Module** (install `esp32` by Espressif Systems via Boards Manager).
3. For `projects/01_temperature_alert_system`, install the **DHT sensor library** by Adafruit.
4. Set Serial Monitor baud rate to **`115200`**.

---

## Author

**Abhishek C M** — Embedded Systems & Firmware Engineer  
[GitHub](https://github.com/Abhicm14)
