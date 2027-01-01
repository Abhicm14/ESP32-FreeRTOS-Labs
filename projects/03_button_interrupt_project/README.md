# Project 03 — Interrupt-Driven Button Upgrade

Replaces a `50 ms` polling button task with a hardware interrupt (`attachInterrupt`), `200 ms` software debounce guard, `xQueueSendFromISR()`, and `portYIELD_FROM_ISR()`.

## Concept Explanation *(Putting ISRs + Queues Together)*
- Polling wastes periodic wake-ups even when no one presses the button.
- Here, `onButtonISR()` executes only on a rising edge, ignores switch bounce within `200 ms`, pushes the press number via `xQueueSendFromISR()`, and wakes `vButtonHandlerTask` (`0%` CPU while idle) immediately via `portYIELD_FROM_ISR()`.

## Wiring
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| Pushbutton | `GPIO 4` | To `3.3V` (`INPUT_PULLDOWN`) |
| Status LED (+ resistor) | `GPIO 16` | Toggles on each debounced press |

## Predict
Before uploading, answer:
1. Why is `Serial.println()` placed inside `vButtonHandlerTask` instead of `onButtonISR()`?
2. If switch contacts bounce twice within `15 ms`, how many queue items does `onButtonISR()` send?

## Run
- **Wiring:** See table above.
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.
- **Expected output *(not tested on hardware)*:**
  ```text
  Button press #1 -> LED ON
  Button press #2 -> LED OFF
  ```

## Why
- Passing the press number through a queue instead of only signaling a flag guarantees burst presses (past the `200 ms` debounce window) are delivered in exact FIFO order without losing counts.

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `DEBOUNCE_MS` from `200` to `0` on a real mechanical button:**
   - *Predicted result:* Multiple phantom press counts fire from a single physical click due to contact bounce.

## Practice
Try the matching exercises in **[practice_questions/07_interrupts_and_timers/PRACTICE.md](../../practice_questions/07_interrupts_and_timers/PRACTICE.md)**.

- **Next →** [ROADMAP](../../ROADMAP.md) — you finished the core track!
