# Lab 1a — Practice Exercises (6 Levels)

Six short exercises using **only Lab 1a concepts**: `xTaskCreate()`, `vTaskDelay()`, `pdMS_TO_TICKS()`, `for (;;)`, basic GPIO/Serial, and a single-writer `volatile bool` in Level 6.

> **Hardware Status:** All 6 solutions compile with **Arduino-ESP32 3.3.12** (`esp32:esp32:esp32`), and **none are tested on hardware yet**. Expected behavior below is predicted from the code.
>
> **ESP32 Stack Reminder:** The stack size argument in `xTaskCreate()` is in **bytes** (not words). All solutions use `2048` bytes per task so `Serial` calls have safe headroom.

*Try each level yourself before opening its folder in [`solutions/`](solutions/).*

---

## Level 1 — Print a Message
- **Goal:** Create one FreeRTOS task that prints `"Hello from FreeRTOS task!"` to the Serial Monitor once every `1000 ms`, leaving `loop()` empty.
- **Wiring:** Standalone ESP32-DevKitC (no external wiring — Serial Monitor at `115200` baud).
- **Expected behavior *(not tested on hardware)*:** `"Hello from FreeRTOS task!"` prints roughly once per second continuously.
- **Hint:** Call `Serial.begin(115200)` in `setup()` before creating the task, and use `vTaskDelay(pdMS_TO_TICKS(1000))` inside `for (;;)`.
- **Why question:** Why must the task function contain `for (;;)` instead of running `Serial.println()` once and returning?
- **Solution:** [`solutions/01_print_message/01_print_message.ino`](solutions/01_print_message/01_print_message.ino)

---

## Level 2 — Drive an LED
- **Goal:** Create one FreeRTOS task that blinks an LED on `GPIO 4` (`500 ms` ON, `500 ms` OFF) with no `Serial` output needed.
- **Wiring:** LED + series resistor (220–330 Ω) from `GPIO 4` to `GND` (active `HIGH`).
- **Expected behavior *(not tested on hardware)*:** The LED turns ON for `500 ms`, then OFF for `500 ms`, repeating indefinitely.
- **Hint:** Set `pinMode(LED_PIN, OUTPUT)` in `setup()` (or before `for (;;)` inside the task) and use `vTaskDelay(pdMS_TO_TICKS(500))` after each `digitalWrite()`.
- **Why question:** Why is `vTaskDelay(pdMS_TO_TICKS(500))` preferred over writing `vTaskDelay(500)` directly?
- **Solution:** [`solutions/02_drive_led/02_drive_led.ino`](solutions/02_drive_led/02_drive_led.ino)

---

## Level 3 — Read a Button
- **Goal:** Create one FreeRTOS task that reads a pushbutton on `GPIO 16` every `100 ms` and prints `"Button PRESSED"` or `"Button released"`.
- **Wiring:** Pushbutton between `GPIO 16` and `3.3V` (internal `INPUT_PULLDOWN` enabled in code).
- **Expected behavior *(not tested on hardware)*:** Prints `"Button released"` every `100 ms` while idle, and `"Button PRESSED"` every `100 ms` while held down.
- **Hint:** Use `pinMode(BUTTON_PIN, INPUT_PULLDOWN)` so the pin reads `LOW` cleanly when the button is not pressed instead of floating.
- **Why question:** What happens to the CPU and other tasks if you remove `vTaskDelay(pdMS_TO_TICKS(100))` from the button-reading loop?
- **Solution:** [`solutions/03_read_button/03_read_button.ino`](solutions/03_read_button/03_read_button.ino)

---

## Level 4 — Control the LED with the Button
- **Goal:** Create one FreeRTOS task that checks the button (`GPIO 16`) every `50 ms` and drives the LED (`GPIO 4`) `HIGH` while pressed and `LOW` when released.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; pushbutton on `GPIO 16` → `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** LED stays OFF when idle, turns ON while the button is held down (within ~`50 ms`), and turns OFF when released.
- **Hint:** Check `if (digitalRead(BUTTON_PIN) == HIGH)` inside `for (;;)` and write the matching LED state before delaying `50 ms`.
- **Why question:** Why does a `50 ms` delay feel responsive to a human finger while still freeing the CPU almost all of the time?
- **Solution:** [`solutions/04_button_controls_led/04_button_controls_led.ino`](solutions/04_button_controls_led/04_button_controls_led.ino)

---

## Level 5 — Two Independent Tasks
- **Goal:** Create two separate FreeRTOS tasks that run independently: one blinks the LED (`GPIO 4`) every `500 ms`, and the other prints `"Heartbeat"` to Serial every `1000 ms`.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; Serial Monitor at `115200` baud.
- **Expected behavior *(not tested on hardware)*:** The LED keeps blinking at `500 ms` ON / `500 ms` OFF while `"Heartbeat"` prints once every `1000 ms`, with neither task slowing down the other.
- **Hint:** Call `xTaskCreate()` twice in `setup()`, once for each task function, both with `2048`-byte stacks and priority `1`.
- **Why question:** Why can `vBlinkTask` and `vMessageTask` keep completely different periods (`500 ms` and `1000 ms`) without you writing any `millis()` timers?
- **Solution:** [`solutions/05_two_independent_tasks/05_two_independent_tasks.ino`](solutions/05_two_independent_tasks/05_two_independent_tasks.ino)

---

## Level 6 — Two Tasks Sharing a `volatile bool` (One Writer)
- **Goal:** Split Level 4 into **two** tasks that communicate through a single global `volatile bool buttonPressed`:
  - `vButtonTask` (the **only writer**) reads `GPIO 16` every `50 ms` and updates `buttonPressed`.
  - `vLedTask` (reader only) reads `buttonPressed` every `50 ms` and drives the LED on `GPIO 4`.
- **Wiring:** LED + resistor on `GPIO 4` → `GND`; pushbutton on `GPIO 16` → `3.3V` (`INPUT_PULLDOWN`).
- **Expected behavior *(not tested on hardware)*:** Holding the button turns the LED ON (within ~`100 ms` worst case across both `50 ms` loops); releasing it turns the LED OFF.
- **Hint:** Declare `volatile bool buttonPressed = false;` at global scope so both tasks see the latest value from memory.
- **Why question:** Why must `buttonPressed` be marked `volatile` here, and why is it safer to have only **one** task writing to it? *(Later labs — `4a` Queues, `5a` Semaphores, `6a` Mutexes — replace raw shared globals when you need multiple writers, event guarantees, or multi-byte data.)*
- **Solution:** [`solutions/06_shared_volatile_bool/06_shared_volatile_bool.ino`](solutions/06_shared_volatile_bool/06_shared_volatile_bool.ino)
