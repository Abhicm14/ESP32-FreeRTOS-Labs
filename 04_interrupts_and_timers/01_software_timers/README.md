# Lab — Software Timers (`timers.h`)

Runs a periodic LED callback (`500 ms` → `300 ms` → stop) and a one-shot timeout callback using FreeRTOS software timers without creating a dedicated task.

## Concept Explanation *(from Study Guide — Part 6: Software Timers)*
- Software timers run inside FreeRTOS's built-in **timer service (daemon) task**.
- `xTimerCreate(name, periodTicks, autoReload, id, callback)`: `pdTRUE` = repeating (auto-reload), `pdFALSE` = one-shot. Check `!= NULL`.
- `xTimerStart()`, `xTimerStop()`, `xTimerReset()`, and `xTimerChangePeriod()` return `pdPASS` on success (always check `xTimerStart()`!).
- **Golden rule:** Never block (`vTaskDelay`, `portMAX_DELAY`) inside a timer callback, or every other timer stalls.

## Predict
Before uploading, answer:
1. After `toggleCount == 5`, does `ledTimer` blink faster or slower?
2. After `xTimerStop(ledTimer, 0)` runs at tick `#10`, how many times does `vOneShotCallback` fire?

## Run
- **Wiring:** Standalone ESP32-DevKitC (onboard LED on `GPIO 2`).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  LED timer tick #1
  ...
  LED timer tick #5
  Period changed to 300 ms
  ...
  LED timer tick #10
  LED timer stopped; resetting one-shot.
  One-shot timer fired once!
  ```

## Why
- Software timers save RAM because you do not need a separate `2048`-byte task stack just to toggle an LED or handle a timeout.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `pdFALSE` to `pdTRUE` in `xTimerCreate("OneShot", ...)`:**
   - *Predicted result:* `"One-shot timer fired once!"` repeats every `1500 ms` forever instead of firing only once.

## Practice
Try the matching exercises in **[practice_questions/07_interrupts_and_timers/PRACTICE.md](../../practice_questions/07_interrupts_and_timers/PRACTICE.md)**.

- **Next →** [projects/03_button_interrupt_project](../../projects/03_button_interrupt_project/README.md)
