# Superloop Problem (Plain Arduino — Zero FreeRTOS)

A tiny plain-Arduino sketch showing **why** a long `delay()` in a single `loop()` freezes every other job.

- **Prerequisite:** Basic Arduino `setup()`, `loop()`, `digitalWrite()`, and `Serial`.
- **Wiring:** Standalone ESP32-DevKitC (onboard LED on `GPIO 2`).
- **Board:** `ESP32 Dev Module` (Arduino-ESP32 **3.3.12** — compiled, **not tested on hardware**).
- **Serial Monitor:** `115200` baud.

## Predict
Before uploading, answer:
1. How long after `"Job A: LED ON..."` prints will `"Job B: button/sensor check FINALLY ran!"` appear?
2. If you press an imaginary button connected to Job B right after the LED turns ON, can Job B notice it immediately?

## What to Watch
1. Notice how **Job B** (*button/sensor check*) cannot run while **Job A** sits inside `delay(3000)`.
2. Every extra job you add to a plain `loop()` makes timing harder to predict.
3. No FreeRTOS APIs are used in this sketch — that is the point!

## Expected Output *(not tested on hardware)*
```text
Job A: LED ON (blocking for 3 seconds...)
... (3 seconds where Job B cannot print) ...
Job A: LED OFF
Job B: button/sensor check FINALLY ran!
```

## Break it
*(Results below are predicted, **not tested on hardware**.)*
1. **Change `delay(3000)` to `delay(10000)`:**
   - *Predicted result:* Job B is frozen for a full `10 seconds` on every cycle — proving that one slow wait blocks the whole `loop()`.
2. **Add another `delay(2000)` right before Job B's `Serial.println()`:**
   - *Predicted result:* Total loop time grows to `13 s` (`10 + 2 + 1`) because plain `loop()` delays simply add together.

- **Next →** [01_basic/1a_task_creation](../../01_basic/1a_task_creation/README.md) — hand a repeating job to a task instead!
