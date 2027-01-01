# Project 01 — FreeRTOS Temperature Alert System

Multi-task ESP32 system that samples a **DHT11** temperature sensor every 2 seconds, triggers threshold-based LED alerts, and supports a **mute button**.

## Concept Explanation *(Putting Basic + Intermediate Together)*
Each FreeRTOS primitive in this project solves **one specific job** — never mix them up:
- **Queue (`tempQueue`):** passes temperature *data* safely from `vsensorTask` → `valertTask` (FIFO copy, no shared float).
- **Binary Semaphore (`buttonSem`):** carries a *signal only* (no data) when the mute button edge is detected.
- **Mutex (`dataMutex`):** protects the shared `mute` flag between `vmuteTask` (writer) and `valertTask` (reader) with ownership locking.
- **`vTaskDelayUntil()`:** keeps DHT11 sampling locked to a steady `2 s` schedule without drift.

## Predict
Before uploading, answer:
1. Which task has the highest priority in `setup()` (`vbuttonTask`, `vmuteTask`, `vsensorTask`, or `valertTask`), and why?
2. If the DHT11 returns `NaN`, does `vsensorTask` still call `xQueueSend()`?
3. When `mute` is toggled ON, what happens to the alert LED regardless of whether temperature is `27 °C` or `32 °C`?

## Wiring
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| DHT11 Data | `GPIO 13` | Temperature sensor (requires Adafruit DHT library) |
| Alert LED | `GPIO 16` | Fast blink ≥ 30 °C, slow blink 25–29 °C, OFF < 25 °C |
| Mute Button | `GPIO 4` | `INPUT_PULLDOWN` (press to toggle mute) |

## FreeRTOS Architecture
| Task | Priority | Stack (bytes) | Role |
| :--- | :---: | :---: | :--- |
| `vbuttonTask` | 3 | 2048 | Edge-detects mute button every 50 ms, signals `buttonSem` |
| `vmuteTask` | 2 | 2048 | Waits on `buttonSem`, toggles `mute` safely under `dataMutex` |
| `vsensorTask` | 2 | 2048 | Reads DHT11 every 2 s (`vTaskDelayUntil`), sends reading via `tempQueue` |
| `valertTask` | 2 | 3072 | Reads `tempQueue` (200 ms timeout), reads `mute` under `dataMutex`, drives LED |

## Expected Serial Output (`115200` baud)
```text
Temperature = 27.00
Alert: Temperature = 27.00  Mute = OFF
Mute is ON
Alert: Temperature = 31.00  Mute = ON
Mute is OFF
```

## How It Works
Combines **Queue** (sensor → alert data flow), **Binary Semaphore** (button → mute event signaling), **Mutex** (safe shared `mute` access between `vmuteTask` and `valertTask`), and **`vTaskDelayUntil`** (drift-free 2 s sampling).

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Delete `xSemaphoreGive(dataMutex);` inside `vmuteTask`:**
   - *Predicted result:* `dataMutex` stays locked forever after the first button press, deadlocking `valertTask` at `xSemaphoreTake(dataMutex, portMAX_DELAY)` so LED updates stop.
2. **Unplug the DHT11 data wire (`GPIO 13`):**
   - *Predicted result:* `sensor.readTemperature()` returns `NaN`, so `vsensorTask` prints `"Sensor Error"` every `2 s` and skips `xQueueSend()`.
