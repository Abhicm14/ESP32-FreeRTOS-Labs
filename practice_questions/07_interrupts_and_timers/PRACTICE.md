# Concept 7 — Interrupts & Software Timers (Part 6)

Practice questions for **FreeRTOS software timers** and **ISR-safe (`FromISR`) APIs**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.

---

## Software Timers

### Periodic & One-Shot Timers
- **Goal:** Create an auto-reload timer (`500 ms`) that toggles `GPIO 2` and a one-shot timer (`3200 ms`) that calls `xTimerStop(blinkTimer, 0)`.
- **Wiring:** Standalone ESP32-DevKitC (onboard LED on `GPIO 2`, Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Prints `"blink timer"` roughly `6` times over `3 s`, then `"one-shot fired: stopping blink timer"` once, and stops blinking.
- **Hint:** Check both `!= NULL` after `xTimerCreate()` and `== pdPASS` after `xTimerStart()`.
- **Why question:** Why must you never call `vTaskDelay()` or block inside a software timer callback?
- **Solution:** [`solutions/01_periodic_oneshot_timer/01_periodic_oneshot_timer.ino`](solutions/01_periodic_oneshot_timer/01_periodic_oneshot_timer.ino)

---

## Interrupts + Timers (`FromISR`)

### Reset an Idle Timeout Timer from a Button ISR
- **Goal:** Run a `3000 ms` one-shot `idleTimer`. Each debounced rising edge on `GPIO 4` calls `xTimerResetFromISR(idleTimer, &woken)` to postpone the timeout.
- **Wiring:** Pushbutton between `GPIO 4` and `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware — real switches may bounce slightly)*:** Pressing the button at least once every `3 s` keeps `"idle timeout!"` from firing; releasing it for `3 s` triggers the message once.
- **Hint:** Use `pdTICKS_TO_MS(xTaskGetTickCountFromISR())` for ISR-safe debounce timing.
- **Why question:** Why must the button ISR call `xTimerResetFromISR()` instead of `xTimerReset()`?
- **Solution:** [`solutions/02_timer_reset_watchdog/02_timer_reset_watchdog.ino`](solutions/02_timer_reset_watchdog/02_timer_reset_watchdog.ino)
