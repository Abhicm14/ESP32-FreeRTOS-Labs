# Lab 03 — Traffic Light Timing

Implements a standard **Green → Yellow → Red** traffic light sequence inside a FreeRTOS task using non-blocking delays.

## Wiring
| LED | ESP32 Pin | Duration |
| :--- | :--- | :---: |
| Green | `GPIO 4` | 3 s |
| Yellow | `GPIO 2` | 1 s |
| Red | `GPIO 5` | 5 s |

## Key FreeRTOS APIs
- `xTaskCreate()` — spawns `vTrafficTask`
- `vTaskDelay(pdMS_TO_TICKS(ms))` — holds each light state without blocking the scheduler

## Expected Output
- **Hardware:** Cycles continuously: Green (3 s) → Yellow (1 s) → Red (5 s). Only one LED is ON at a time (no Serial output).

## How It Works
Every state explicitly sets all three LEDs (`HIGH`/`LOW`) before calling `vTaskDelay()`. See **`02b_traffic_light_helper/`** for a cleaner refactored version using a helper function.
