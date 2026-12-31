# Lab 1a — Task Creation

Creates one FreeRTOS task that blinks an LED on `GPIO 4` every `500 ms` and logs its state over Serial.

## Problem
In a single `loop()`, every wait holds up the whole sketch. How do you hand a repeating job (blinking + logging) to the FreeRTOS scheduler so `loop()` stays empty?

## Predict
Before uploading, answer:
1. If `loop()` is empty, does the LED still blink?
2. What will print on Serial every `500 ms`?
3. What unit is `2048` in `xTaskCreate(vLEDTask, "LED Task", 2048, NULL, 1, NULL)` on ESP32 Arduino — bytes or words?

## Run
- **Wiring:** LED (+ series resistor) on `GPIO 4` (active `HIGH`).
- **Board:** `ESP32 Dev Module` (`ESP32-D0WD-V3`, Arduino-ESP32 **3.3.12**).
- **Status:** Hardware tested — passed on `ESP32-D0WD-V3` (Serial output checked; LED blink checked on the onboard LED `GPIO 2` in a temporary copy). **External LED on `GPIO 4` not tested.**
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
- `setup()` calls `xTaskCreate()` once to register `vLEDTask` with its own private stack and priority `1`, then returns.
- Inside `for (;;)`, `vTaskDelay(pdMS_TO_TICKS(500))` puts the task into the **Blocked** state instead of spinning the CPU.
- **Stack size note:** On ESP32 Arduino, the stack size argument (`2048`) is in **bytes** (not words, unlike many upstream FreeRTOS tutorials). `2048` bytes is safer than `1024` bytes when calling `Serial`.

## Break it
*(Results below are predicted, **not yet tested on hardware**.)*
1. **Change `for (;;)` so the task returns** (remove the infinite loop).
   - *Predicted result:* A FreeRTOS task must never return. Returning from a task function causes a crash/abort/watchdog reset.
2. **Lower stack size from `2048` to `512` bytes** (keeping `Serial.println()`).
   - *Predicted result:* Stack overflow panic and reboot loop when the task runs.

## Practice
Try the 6 progressive exercises (with solutions) in **[PRACTICE.md](PRACTICE.md)**.

- **Next →** [traffic_light_timing](../traffic_light_timing/README.md) — reuse `xTaskCreate` + `vTaskDelay` for an easy multi-LED win!
