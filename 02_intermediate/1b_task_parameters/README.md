# Lab 02 — Reusing One Task Function (`pvParameters`)

Runs **two independent LED tasks** from a **single** task function by passing each task a different pin number through `pvParameters`.

## Concept Explanation *(from Study Guide — Concept 4 Intermediate: Task Handles & `pvParameters`)*
- You do **not** need to copy-paste duplicate task functions just to blink two LEDs or read two buttons.
- One task function can run multiple times — each instance gets its **own private stack** and receives its own value through `void *pvParameter`.

**Block 1 — Task handle (optional):**
```cpp
TaskHandle_t taskHandle; // pass &taskHandle as arg 6 only if you control the task later
```
**Block 2 — Passing an integer value:**
- Send: `(void *)ledPin` as argument 4 of `xTaskCreate()`.
- Receive inside the task: `int pin = (int)pvParameter;`

## Wiring
| Component | ESP32 Pin |
| :--- | :--- |
| LED 1 (+ resistor) | `GPIO 2` |
| LED 2 (+ resistor) | `GPIO 4` |

## Key FreeRTOS APIs
- `xTaskCreate(..., (void *)ledPin, ...)` — passes the pin number as a generic pointer
- `vTaskDelay(pdMS_TO_TICKS(500))` — independent non-blocking delay per task

## Expected Output
- **Hardware:** Both LEDs blink ON for 500 ms and OFF for 500 ms independently (no Serial output).

## How It Works
Instead of duplicating `vLED1_Task` and `vLED2_Task`, both tasks execute `vLED_Task`. Each task has its **own stack and local variables**, so `int pin = (int)pvParameter;` safely holds a different GPIO for each task.

- **Next →** [2b_context_switch](../2b_context_switch/README.md)
