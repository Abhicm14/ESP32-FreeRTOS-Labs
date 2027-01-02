# Lab 1a — Task Creation

Creates one FreeRTOS task that blinks an LED on `GPIO 4` every `500 ms` and logs its state over Serial.

## Concept Explanation *(from Study Guide — Concept 1a: Tasks, Part 1)*
- A task is a function that **never returns**.
- Each task gets its own **private stack** (memory for its local variables and saved state).
- The FreeRTOS kernel creates and schedules tasks automatically.

**Block 1 — Task function signature:**
```cpp
void taskFunction(void *pvParameter)
{
  (void)pvParameter; // mark unused to avoid compiler warnings
  for (;;)
  {
    /* your work + a blocking call */
  }
}
```
- Return type is always `void`. Argument is one generic pointer `void *pvParameter`.

**Block 2 — Creating a task:**
```cpp
xTaskCreate(taskFunction, "name", stackSize, parameterValue, priority, handleArg);
```
- **Arg 1:** exact function name · **Arg 2:** short text label
- **Arg 3:** stack size (**bytes** on ESP32 Arduino — not words!)
- **Arg 4:** parameter value sent as `void *` (or `NULL`)
- **Arg 5:** priority (higher number = higher importance; `0` is Idle)
- **Arg 6:** `&taskHandle` if you control it later, or `NULL`
- **Return:** `BaseType_t` (`pdPASS` = created, `pdFAIL` = failed)

## Problem
In a single `loop()`, every wait holds up the whole sketch. How do you hand a repeating job (blinking + logging) to the FreeRTOS scheduler so `loop()` stays empty?

## Predict
Before uploading, answer:
1. If `loop()` is empty, does the LED still blink?
2. What will print on Serial every `500 ms`?
3. What unit is `2048` in `xTaskCreate(vLEDTask, "LED Task", 2048, NULL, 1, NULL)` on ESP32 Arduino — bytes or words?

## Run
- **Wiring:** LED (+ series resistor) on `GPIO 4` (active `HIGH`).
- **LED note:** This sketch uses an external LED on GPIO 4. The onboard LED (GPIO 2) will not blink unless you change the pin.
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Compiled after adding the `pdPASS` check (**updated sketch not re-tested on hardware**). The earlier version passed on `ESP32-D0WD-V3` (Serial output checked; LED blink checked on the onboard LED `GPIO 2` in a temporary copy). **External LED on `GPIO 4` not tested.**
- **Serial Monitor:** `115200` baud.
- **Expected output *(Serial passed on hardware; LED verified on onboard `GPIO 2` only, not external `GPIO 4`)*:**
  - LED toggles ON for `500 ms`, OFF for `500 ms`.
  - Serial prints:
    ```text
    LED ON
    LED OFF
    LED ON
    LED OFF
    ```

## Why
- `setup()` calls `xTaskCreate()` once to register `vLEDTask` with its own private stack and priority `1`, checks that the return value is `pdPASS` (printing an error message if it fails), then returns.
- Inside `for (;;)`, `vTaskDelay(pdMS_TO_TICKS(500))` puts the task into the **Blocked** state instead of spinning the CPU.
- **Stack size note:** On ESP32 Arduino, the stack size argument (`2048`) is in **bytes** (not words, unlike many upstream FreeRTOS tutorials). `2048` bytes is safer than `1024` bytes when calling `Serial`.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Change `for (;;)` so the task returns** (remove the infinite loop).
   - *Predicted result:* A FreeRTOS task must never return. Returning from a task function causes a crash/abort/watchdog reset.
2. **Lower stack size from `2048` to `512` bytes** (keeping `Serial.println()`).
   - *Predicted result:* Stack overflow panic and reboot loop when the task runs.

## Practice
After reading the concept explanation and running this lab, try the matching exercises (with solutions) in **[practice_questions/01_tasks/PRACTICE.md](../../practice_questions/01_tasks/PRACTICE.md)**.

- **Next →** [2a_context_switch](../2a_context_switch/README.md) — see two tasks share Core 1!

*Optional extras:* [traffic_light_timing](../../extras/traffic_light_timing/README.md), [traffic_light_helper](../../extras/traffic_light_helper/README.md), and [core_id](../../extras/core_id/README.md).
