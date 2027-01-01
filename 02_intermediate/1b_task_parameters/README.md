# Lab 02 — Reusing One Task Function (`pvParameters`)

Runs **two independent LED tasks** from a **single** task function by passing each task a different pin number through `pvParameters`.

## Concept Explanation *(from Study Guide — Concept 1b: Task Handles & `pvParameters`, Part 2)*
- You do **not** need to copy-paste duplicate task functions just to blink two LEDs or read two buttons.
- One task function can run multiple times — each instance gets its **own private stack** and receives its own value through `void *pvParameter`.

**Block 1 — Task handle (optional):**
```cpp
TaskHandle_t taskHandle; // pass &taskHandle as arg 6 only if you control the task later
```
**Block 2 — Passing an integer value:**
- Send: `(void *)ledPin` as argument 4 of `xTaskCreate()`.
- Receive inside the task: `int pin = (int)pvParameter;`

## Predict
Before uploading, answer:
1. Both tasks run the **exact same function** `vLED_Task`. Do they overwrite each other's local `int pin` variable?
2. In `setup()`, `led1Pin` is `2` and `led2Pin` is `4`. What values do `"TASK A"` and `"TASK B"` receive inside `pvParameter`?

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

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Pass `&led1Pin` instead of `(void *)led1Pin` (while keeping `int pin = (int)pvParameter;`):**
   - *Predicted result:* `pin` receives a **memory address** instead of `2`, so `digitalWrite()` writes to an invalid GPIO and the LED never blinks properly.
2. **Change `int pin = (int)pvParameter;` to a global `int pin;`:**
   - *Predicted result:* `"TASK B"` overwrites `"TASK A"`'s pin number with `4`, so `GPIO 2` stops blinking and only `GPIO 4` gets toggled by both tasks.

- **Next →** [2b_context_switch](../2b_context_switch/README.md)
