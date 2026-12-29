# Lab 01 — Task Creation

Creates a single FreeRTOS task on ESP32 that blinks an LED every 500 ms and logs its state over Serial.

## Wiring
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| LED (+ resistor) | `GPIO 4` | Active `HIGH` |

## Key FreeRTOS APIs
- `xTaskCreate()` — spawns the task with its own stack (`1024`) and priority (`1`)
- `vTaskDelay(pdMS_TO_TICKS(500))` — non-blocking delay that yields the CPU to other tasks

## Expected Output
- **Hardware:** LED toggles ON for 500 ms, OFF for 500 ms continuously.
- **Serial Monitor (`115200` baud):**
  ```text
  LED ON
  LED OFF
  LED ON
  LED OFF
  ```

## How It Works
`setup()` creates `vLEDTask` and returns, leaving `loop()` empty. Inside `for (;;)`, `vTaskDelay()` puts the task into the **Blocked** state instead of wasting CPU cycles in a busy wait.
