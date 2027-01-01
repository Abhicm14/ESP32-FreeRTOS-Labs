# Concept 1 — Tasks, Timing & Control (`1a → 1b → 1c`)

Practice questions ordered strictly following the Study Guide PDF: **Basic (`1a`) → Time & Control → Intermediate (`1b`) → Advanced (`1c`)**.

> **Status:** All solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`); **not tested on hardware**.
>
> **ESP32 Stack Reminder:** Stack sizes are in **bytes** (not words). All solutions use `2048` bytes per task.

---

## 1a — Basic: Create a Task & Basic I/O

### Create a Task — Print a Message
- **Goal:** Create one FreeRTOS task that prints `"Hello from FreeRTOS task!"` once every `1000 ms`, leaving `loop()` empty.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"Hello from FreeRTOS task!"` prints roughly once per second continuously.
- **Hint:** Call `Serial.begin(115200)` in `setup()` before creating the task, and use `vTaskDelay(pdMS_TO_TICKS(1000))` inside `for (;;)`.
- **Why question:** Why must the task function contain `for (;;)` instead of running `Serial.println()` once and returning?
- **Solution:** [`solutions/01_print_message/01_print_message.ino`](solutions/01_print_message/01_print_message.ino)

### Drive an LED
- **Goal:** Create one FreeRTOS task that blinks an LED on `GPIO 4` (`500 ms` ON, `500 ms` OFF).
- **Wiring:** LED + series resistor (220–330 Ω) from `GPIO 4` to `GND` (active `HIGH`).
- **Expected behavior *(not tested on hardware)*:** LED turns ON for `500 ms`, OFF for `500 ms`, repeating indefinitely.
- **Hint:** Set `pinMode(LED_PIN, OUTPUT)` and call `vTaskDelay(pdMS_TO_TICKS(500))` after each `digitalWrite()`.
- **Why question:** Why is `vTaskDelay(pdMS_TO_TICKS(500))` preferred over writing `vTaskDelay(500)` directly?
- **Solution:** [`solutions/02_drive_led/02_drive_led.ino`](solutions/02_drive_led/02_drive_led.ino)

### Read a Button
- **Goal:** Create one FreeRTOS task that reads a pushbutton on `GPIO 16` every `100 ms` and prints `"Button PRESSED"` or `"Button released"`.
- **Wiring:** Pushbutton between `GPIO 16` and `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** Prints `"Button released"` every `100 ms` while idle, and `"Button PRESSED"` while held down.
- **Hint:** Use `pinMode(BUTTON_PIN, INPUT_PULLDOWN)` so the pin reads `LOW` cleanly when released.
- **Why question:** What happens to the CPU and other tasks if you remove `vTaskDelay(pdMS_TO_TICKS(100))`?
- **Solution:** [`solutions/03_read_button/03_read_button.ino`](solutions/03_read_button/03_read_button.ino)

### Control the LED with the Button
- **Goal:** One task checks `GPIO 16` every `50 ms` and drives `GPIO 4` `HIGH` while pressed and `LOW` when released.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; pushbutton on `GPIO 16` → `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** LED stays OFF while idle, ON while held (within ~`50 ms`), OFF when released.
- **Hint:** Check `if (digitalRead(BUTTON_PIN) == HIGH)` inside `for (;;)` before delaying `50 ms`.
- **Why question:** Why does a `50 ms` delay feel responsive to a human finger while freeing the CPU almost all of the time?
- **Solution:** [`solutions/04_button_controls_led/04_button_controls_led.ino`](solutions/04_button_controls_led/04_button_controls_led.ino)

### Two Independent Tasks
- **Goal:** Two tasks: one blinks `GPIO 4` every `500 ms`, the other prints `"Heartbeat"` every `1000 ms`.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; Serial Monitor at `115200` baud.
- **Expected behavior *(not tested on hardware)*:** LED keeps `500 ms` blink timing while `"Heartbeat"` prints every `1000 ms`.
- **Hint:** Call `xTaskCreate()` twice in `setup()` with `2048`-byte stacks and priority `1`.
- **Why question:** Why can the two tasks keep different periods without any `millis()` timers?
- **Solution:** [`solutions/05_two_independent_tasks/05_two_independent_tasks.ino`](solutions/05_two_independent_tasks/05_two_independent_tasks.ino)

### Two Tasks Sharing a `volatile bool` (One Writer)
- **Goal:** Split the button+LED lab into `vButtonTask` (sole writer) and `vLedTask` (reader) sharing `volatile bool buttonPressed`.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; pushbutton on `GPIO 16` → `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** Holding the button turns the LED ON (within ~`100 ms` worst case); releasing turns it OFF.
- **Hint:** Declare `volatile bool buttonPressed = false;` at global scope.
- **Why question:** Why must `buttonPressed` be `volatile` here, and why is having only one writer important?
- **Solution:** [`solutions/06_shared_volatile_bool/06_shared_volatile_bool.ino`](solutions/06_shared_volatile_bool/06_shared_volatile_bool.ino)

---

## Time & Delay (PDF Concepts 2 & 4)

### Exact Periodic Timing (`vTaskDelayUntil`)
- **Goal:** Print `xTaskGetTickCount()` every exact `1000 ms` even after a `200 ms` simulated work delay.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** Printed ticks step by about `1000` (not `1200`) at `1000 Hz`.
- **Hint:** Initialize `TickType_t lastWake = xTaskGetTickCount();` once **before** `for (;;)`.
- **Why question:** What happens if you call `vTaskDelay(pdMS_TO_TICKS(1000))` instead of `vTaskDelayUntil()`?
- **Solution:** [`solutions/07_delay_until_periodic/07_delay_until_periodic.ino`](solutions/07_delay_until_periodic/07_delay_until_periodic.ino)

---

## Task Control (PDF Concept 3)

### Suspend & Resume Another Task
- **Goal:** Save a `TaskHandle_t` for `vLogTask` (`500 ms` prints) so `vControlTask` pauses it for `2 s` and resumes it every `2 s`, both on Core `1`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `Active...` prints ~`4` times, pauses `2 s` after `>> Suspended`, then resumes after `>> Resumed`.
- **Hint:** Pass `&blinkLogHandle` as argument 6 of `xTaskCreatePinnedToCore()`, and pass `blinkLogHandle` (no `&`) to `vTaskSuspend`/`vTaskResume`.
- **Why question:** How much CPU does `vLogTask` consume while in the Suspended state?
- **Solution:** [`solutions/08_suspend_resume_task/08_suspend_resume_task.ino`](solutions/08_suspend_resume_task/08_suspend_resume_task.ino)

---

## 1b — Intermediate: Reusing One Task Function

### Pass Pin Numbers via `pvParameters`
- **Goal:** Blink two LEDs (`GPIO 2` and `GPIO 4`) using **one** task function `vBlinkPin()` called twice with different `(void *)pin` parameters.
- **Wiring:** Onboard LED on `GPIO 2` + external LED (+ resistor) on `GPIO 4`.
- **Expected behavior *(not tested on hardware)*:** Both LEDs blink ON `400 ms` / OFF `400 ms` independently.
- **Hint:** Cast `(void *)2` and `(void *)4` in `xTaskCreate()`, and recover `int pin = (int)pvParameter;` inside `vBlinkPin()`.
- **Why question:** Why don't the two task instances overwrite each other's local `pin` variable?
- **Solution:** [`solutions/09_reuse_task_pvparam/09_reuse_task_pvparam.ino`](solutions/09_reuse_task_pvparam/09_reuse_task_pvparam.ino)

---

## 1c — Advanced: Stack Watermark & Task State

### Inspect Free Stack Bytes & Live State
- **Goal:** Pin `vWorker` to Core `0` (`2048` B) and `vInspector` to Core `1` (`2048` B). Print `uxTaskGetStackHighWaterMark(NULL)` in bytes and `eTaskGetState(workerHandle)`.
- **Wiring:** Standalone ESP32-DevKitC (Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware — exact byte count varies)*:** Prints `Worker free stack (bytes) = <value>` every `1.5 s`, and usually state code `2` (`eBlocked`) while `vWorker` sleeps (occasionally `0`/`1` if sampled right when `vWorker` wakes).
- **Hint:** Keep `workerHandle` global and save it via `&workerHandle` in `xTaskCreatePinnedToCore()`.
- **Why question:** What units does `uxTaskGetStackHighWaterMark()` return on ESP32 Arduino, and what margin should you keep?
- **Solution:** [`solutions/10_stack_watermark_state/10_stack_watermark_state.ino`](solutions/10_stack_watermark_state/10_stack_watermark_state.ino)
