# Lab 2c — Hardware Interrupts & `portYIELD_FROM_ISR`

Replaces button polling with a hardware interrupt (`attachInterrupt`) that wakes a handler task immediately using `xSemaphoreGiveFromISR()` and `portYIELD_FROM_ISR()`.

## Concept Explanation *(from Study Guide — Concept 2c: Context Switch & ISRs, Part 3)*
- Keep Interrupt Service Routines (**ISRs**) ultra-short and mark them **`IRAM_ATTR`** on ESP32.
- Never call `Serial.print()`, `delay()`, or blocking FreeRTOS calls inside an ISR — only **`FromISR`** variants.
- `portYIELD_FROM_ISR(woken)` switches straight to a higher-priority woken task as the ISR exits instead of waiting for the next tick.

## Predict
Before uploading, answer:
1. Why does `buttonISR()` pass `&xHigherPriorityTaskWoken` to `xSemaphoreGiveFromISR()`?
2. How much CPU does `vHandlerTask` use while the button is not pressed?

## Run
- **Wiring:** Pushbutton between `GPIO 4` and `3.3V` (`INPUT_PULLDOWN`).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware — real switches may bounce without debounce)*:**
  ```text
  Button interrupt handled in task!
  ```

## Why
- Hardware edge detection eliminates the `50 ms` polling loop: the CPU sleeps at `0%` until a rising edge arrives, and `portYIELD_FROM_ISR()` dispatches `vHandlerTask` immediately.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Call `Serial.println("ISR!");` directly inside `buttonISR()`:**
   - *Predicted result:* Unsafe inside interrupt context — can cause watchdog resets or Guru Meditation crashes on ESP32.

## Practice
Try the matching exercises in **[practice_questions/02_context_switch/PRACTICE.md](../../practice_questions/02_context_switch/PRACTICE.md)**.

- **Next →** [3c_max_priorities_and_starvation](../3c_max_priorities_and_starvation/README.md)
