# Project 02 — Home Security Alarm System (FSM + FreeRTOS)

A 4-task, 3-state (`DISARMED`, `ARMED`, `TRIGGERED`) home security alarm built on ESP32 using a **finite state machine (FSM)** synchronized with a queue, binary semaphore, and mutex.

## Concept Explanation *(FSM + Queue + Binary Semaphore + Mutex)*
A **Finite State Machine (FSM)** keeps system behavior predictable by allowing only explicit states (`DISARMED` → `ARMED` → `TRIGGERED`) and defined transitions:
- **Binary Semaphore (`motionSem`):** signals PIR motion edges (event only, no payload).
- **Mutex (`dataMutex`):** guarantees checking and changing `mode` + queueing its event happen **atomically** under one lock — preventing a race where a disarm gets overwritten by an alarm trigger.
- **Queue (`eventQueue`, send timeout `0` inside lock):** decouples slow `Serial` logging (`vloggerTask`, priority `1`) from fast input handling (`vbuttonTask`, priority `3`).

## Predict
Before uploading, answer:
1. The system starts in `MODE_DISARMED`. What happens when the PIR sensor detects motion while disarmed?
2. Why do both `vbuttonTask` and `valarmTask` pass timeout `0` (not `portMAX_DELAY`) to `xQueueSend(eventQueue, &ev, 0)` while holding `dataMutex`?
3. If the alarm is currently `MODE_TRIGGERED` and you press the button on `GPIO 4`, what mode does the system enter and what message prints?

## Wiring
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| PIR Motion Sensor | `GPIO 13` | Rising edge triggers `motionSem` |
| Arm/Disarm Button | `GPIO 4` | `INPUT_PULLDOWN` (cycles system mode) |
| Status LED | `GPIO 16` | Slow blink (Disarmed), solid ON (Armed), fast blink (Triggered) |
| Buzzer | `GPIO 17` | Pulses with LED while Triggered |

## FreeRTOS Architecture
| Task | Priority | Stack (bytes) | Role |
| :--- | :---: | :---: | :--- |
| `vbuttonTask` | 3 | 2048 | Updates FSM `mode` and queues event (timeout `0`) under `dataMutex` |
| `vmotionTask` | 2 | 2048 | Rising-edge detects PIR every 50 ms, signals `motionSem` |
| `valarmTask` | 2 | 2048 | Consumes `motionSem`, transitions `ARMED` → `TRIGGERED` & queues event (timeout `0`) under `dataMutex`, drives LED & buzzer |
| `vloggerTask` | 1 | 2048 | Blocks on `eventQueue` and prints human-readable state transitions |

## Expected Serial Output (`115200` baud)
```text
Motion detected (disarmed) - ignored
System ARMED
ALARM! Motion detected while armed
Alarm stopped - System DISARMED
```

## How It Works
Separating logging (`vloggerTask`, priority 1) from input handling (`vbuttonTask`, priority 3) keeps the UI responsive while printing events cleanly through a queue. Both `vbuttonTask` and `valarmTask` update `mode` and enqueue its event (timeout `0`) under the same `dataMutex` lock, so event log order always matches state transition order without blocking while holding the mutex. If the queue is full, a drop message is printed to Serial.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Move `mode = MODE_TRIGGERED;` outside `dataMutex` in `valarmTask` (checking `mode == MODE_ARMED` in one lock, then setting `MODE_TRIGGERED` in a second lock):**
   - *Predicted result:* Reintroduces a **race condition** — pressing the disarm button between the two locks can be overwritten by `MODE_TRIGGERED`, sounding the alarm while you think it is disarmed.
2. **Shrink `eventQueue` from `10` to `1`, slow `vloggerTask` by adding `vTaskDelay(pdMS_TO_TICKS(5000));` after printing, and trigger button + motion rapidly:**
   - *Predicted result:* Because `vloggerTask` leaves the `1`-slot queue occupied while sleeping `5 s`, a second event sent before it wakes makes `xQueueSend(eventQueue, &ev, 0)` return `errQUEUE_FULL` (`!= pdPASS`), printing `"Event queue full - ... event dropped"` without blocking the mutex. *(Without slowing `vloggerTask`, a priority-1 logger can still drain the queue fast enough to avoid overflowing.)*
