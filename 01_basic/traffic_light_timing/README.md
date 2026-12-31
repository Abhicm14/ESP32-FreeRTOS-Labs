# Lab — Traffic Light Timing (Basic)

Implements a standard **Green → Yellow → Red** traffic light sequence inside a FreeRTOS task using only the `1a` APIs (`xTaskCreate` + `vTaskDelay`).

## Wiring
| LED | ESP32 Pin | Duration |
| :--- | :--- | :---: |
| Green | `GPIO 4` | 3 s |
| Yellow | `GPIO 2` | 1 s |
| Red | `GPIO 5` | 5 s |

## Key FreeRTOS APIs
- `xTaskCreate()` — spawns `vTrafficTask`
- `vTaskDelay(pdMS_TO_TICKS(ms))` — holds each light state without blocking the scheduler

## Status
- Compiled with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

## Expected Output *(not tested on hardware)*
- **Hardware:** Cycles continuously: Green (3 s) → Yellow (1 s) → Red (5 s). Only one LED is ON at a time (no Serial output).

## How It Works
Every state explicitly sets all three LEDs (`HIGH`/`LOW`) before calling `vTaskDelay()`. See **[traffic_light_helper/](../traffic_light_helper/README.md)** for a cleaner refactored version using a helper function.

- **Next →** [traffic_light_helper](../traffic_light_helper/README.md)
