# Study Guide Audit (`PDF` & `docs/FreeRTOS_Study_Guide.md`)

Audits [`resources/FreeRTOS_10_Concepts_Study_Guide.pdf`](resources/FreeRTOS_10_Concepts_Study_Guide.pdf) (70 pages, Parts 0–7) and [`docs/FreeRTOS_Study_Guide.md`](docs/FreeRTOS_Study_Guide.md) (2,608 lines, earlier 1–10 order) against the repository sketches and **ESP32 dual-core FreeRTOS** behavior.

> **Scope note:** Neither document was modified. None of the PDF/Markdown code examples were compiled with Arduino-ESP32 **3.3.12** or tested on hardware. SDK macro checks below cite the installed `esp32-libs/3.3.12` headers directly.

---

## 1. Dual-Core Behavior & Task Pinning

| PDF Page | MD Section / Line | Problem | Recommended Fix |
| :--- | :--- | :--- | :--- |
| p. 4–5 | Concept 1 Adv (`L195–L211`) | Uses unpinned `xTaskCreate()`, yet Hands-On says *"Check: tasks pinned to different cores print different numbers."* Unpinned tasks may land on either core or the same core. | Either use `xTaskCreatePinnedToCore(..., 0)` / `xTaskCreatePinnedToCore(..., 1)` or reword Hands-On to say *"observe which core FreeRTOS picked."* |
| p. 22 | Concept 5 Basic (`L929–L932`) | **2a Context Switch** Hands-On tells learners to print counters at 100 ms and 300 ms without mentioning core pinning. On dual-core ESP32, unpinned tasks can run simultaneously on Cores 0 and 1 instead of context-switching on one core. | Pin both tasks to **Core 1** (matching `01_basic/2a_context_switch/`) and note that print order between equal-priority tasks waking on the same tick is **not guaranteed**. |
| p. 23–24 | Concept 6 Basic (`L1127–L1151`) | **3a Priorities & Preemption** uses unpinned `xTaskCreate()` for priority `2` vs `1`. On dual-core ESP32, both tasks can execute in parallel on different cores, hiding preemption. | Pin both tasks to **Core 1** (matching `01_basic/3a_priorities_and_preemption/`). |
| p. 34–35 | Concept 5 Int (`L1002–L1003`) | **2b Context Switch** creates `SENSOR` and `DISPLAY` with unpinned `xTaskCreate()` at **equal priority `1`**. Does not guarantee `DISPLAY` wakes immediately inside `xQueueSend()`. | Pin both to **Core 1** and raise `DISPLAY` priority to `2` (matching `02_intermediate/2b_context_switch/`). |
| p. 37 | Concept 6 Int (`L1230–L1231`) | **3b Priority Get/Set** creates `SIM` and `CONTROL` unpinned, so raising priority `1 -> 3` may have no visible preemption effect if they land on different cores. | Pin both tasks to the same core (e.g. Core 1) when demonstrating dynamic priority preemption. |
| p. 44–45 | Concept 9 Int (`L2102–L2103`) | **6b Mutex** creates `SENSOR` and `ALARM` unpinned with no mention of true dual-core concurrent access; also calls `Serial.print()` inside the mutex lock, contradicting the PDF's own Never-Do rule (p. 70: *"Never delay or print long work inside a mutex lock."*). | Copy `tempC`/`humPct` to local variables under the mutex, unlock, then call `Serial.print()`. Mention dual-core races explicitly. |
| p. 48–49 | Concept 5 Adv (`L1099–L1101`) | `taskYIELD()` Hands-On uses unpinned equal-priority tasks. If they run on separate cores, yielding is unnecessary to let the other task run. | Pin both tasks to the same core (Core 1) when testing `taskYIELD()`. |
| p. 50–51 | Concept 6 Adv (`L1310–L1311`) | **Starvation demo claim is false for unpinned tasks:** *"Remove the delay in urgent task: heartbeat freezes. Starvation, proven."* On dual-core ESP32, `HEART` can keep running on the other core. | Pin both `URGENT` and `HEART` to the **same core** (Core 1 — not Core 0, where starving system/Wi-Fi tasks triggers the Task Watchdog Timer). |

---

## 2. Stack Sizes in Bytes & Watermark Units

| PDF Page | MD Section / Line | Problem | Recommended Fix |
| :--- | :--- | :--- | :--- |
| p. 20 | Concept 4 Basic (`L694`) | **1a** uses `1024` bytes for `vLedTask`. Repo `1a_task_creation` also prints over `Serial`, so `1a` was bumped to `2048` bytes on branch `fix/batch-a-accuracy`. | Recommend `2048` bytes minimum whenever `Serial` may be added (consistent with PDF p. 70 *"Default start: 2048"*). |
| p. 23 | Concept 6 Basic (`L1132`) | **3a** skeleton uses `1024` bytes for `vLedTask` (fine without `Serial`, tight if `Serial` is added). | Use `2048` bytes to match the PDF's own p. 70 rule. |
| p. 31 | Concept 4 Int (`L754–L755`) | **1b** skeleton uses `1024` bytes for `vLedTask` (repo `1b_task_parameters` also uses `1024`, no `Serial`). | Add a comment reminding learners that `1024` is in **bytes** (not words) and to increase to `2048` before adding `Serial.print()`. |
| p. 51 | Concept 6 Adv (`L1311`) | **Contradicts p. 70 thumb rule:** `HEART` calls `Serial.println("alive")` with only **`1024` bytes** of stack — high stack-overflow risk on Arduino-ESP32. | Raise `HEART` stack to at least `2048` bytes (and add a brief note that ESP32 stack sizes are in bytes). |
| p. 19, p. 70 | Concept 4 Basic (`L669`) | PDF correctly states ESP32 Arduino stack size is in **bytes** (unlike upstream FreeRTOS docs that use words). However, several basic code sketches in the repo didn't repeat this warning (fixed for `1a`–`6a`, `2b`, and `02c` on `fix/batch-a-accuracy`). | Keep the p. 19/p. 70 statement prominent and repeat *"bytes, not words"* in every starter sketch comment. |
| p. 46–47 | Concept 4 Adv (`L823`, `L858`) | States `uxTaskGetStackHighWaterMark(NULL)` returns **free stack bytes**. This **is accurate on Arduino-ESP32 `3.3.12`**, because `portmacro.h` defines `#define portSTACK_TYPE uint8_t` and `typedef portSTACK_TYPE StackType_t;` — **verified in installed SDK**: `esp32-libs/3.3.12/include/freertos/FreeRTOS-Kernel/portable/xtensa/include/freertos/portmacro.h` lines 88 & 91. *(Note: `uxTaskGetStackHighWaterMark()` counts units of `StackType_t`, so on upstream FreeRTOS ports where `StackType_t` is 32-bit, it returns **words** instead.)* | Keep "bytes" for ESP32 Arduino, and add a brief note warning readers that upstream FreeRTOS tutorials return **words** (`StackType_t` is port-dependent). |

---

## 3. Priorities & Scheduling

| PDF Page | MD Section / Line | Problem | Recommended Fix |
| :--- | :--- | :--- | :--- |
| p. 23 | Concept 6 Basic (`L1123`) | Says *"Equal priority: both can run. Switching needs block/yield points."* Omits **round-robin time slicing**, which **is enabled by default** in Arduino-ESP32 `3.3.12` (`#define configUSE_PREEMPTION 1` and `#define configUSE_TIME_SLICING 1` — **verified in installed SDK**: `esp32-libs/3.3.12/include/freertos/config/include/freertos/FreeRTOSConfig.h` lines 86 & 94). | Clarify that with `configUSE_TIME_SLICING == 1`, equal-priority ready tasks also alternate on tick interrupts even without explicit `vTaskDelay()` / `taskYIELD()`. |
| p. 50–51 | Concept 6 Adv (`L1310`) | Runs a task at **`configMAX_PRIORITIES - 1`** (`24`, since `#define configMAX_PRIORITIES ( 25 )` — **verified in installed SDK**: `esp32-libs/3.3.12/include/freertos/config/include/freertos/FreeRTOSConfig.h` line 93) and suggests removing its delay. Doesn't warn that hogging the highest priority can starve system tasks (e.g., Timer Daemon, Wi-Fi/BLE, IPC) and trip the Task Watchdog Timer. | Add a warning and pin the starvation demo to **Core 1** using a modest priority (e.g., `3` vs `1`) rather than `configMAX_PRIORITIES - 1`. |
| p. 65–66 | Concept 5 Adv (`L1060–L1083`), Part 6 | Button ISR examples (`vButtonIsr`) attach a rising-edge interrupt with no mention of **mechanical switch bounce** triggering multiple semaphore gives per press. | Note that real pushbuttons bounce and need hardware/software debouncing. |

---

## 4. Syntax Errors, Logic Caveats & Repo Drift

| PDF Page | MD Section / Line | Problem | Recommended Fix |
| :--- | :--- | :--- | :--- |
| **p. 58** | Concept 9 Adv (`L2176`) | **Compile error (typo):** `Serial.print" hum=");` is missing its opening parenthesis `(`. | Fix to `Serial.print(" hum=");`. |
| p. 1 | `L14` | Says examples are *"checked for simulator/host behavior where noted"* — vague and does not state compile status against Arduino-ESP32 **3.3.12** or pending hardware tests. | Update to state clearly which examples were compiled with Arduino-ESP32 **3.3.12** and which are not yet tested on hardware. |
| p. 29–30 | Concept 9 Basic (`L1975–L1988`) | Uses placeholder functions `readTemp()`, `readHum()`, and `print()` (not compilable as written), whereas repo `6a_mutexes` uses a runnable `sharedCounter`. | Label clearly as pseudocode or replace with a runnable sketch. |
| p. 42–43 | Concept 8 Int (`L1790–L1815`) | `sharedTemp` is written by `vSensorTask` and read by `vDisplayTask` with **no mutex** — relies strictly on the binary semaphore handshake and the 2 s delay to avoid races. | Add a note that this pattern only stays race-free if the producer never overwrites `sharedTemp` before the consumer finishes reading it (a **queue** or **mutex** is safer). |
| p. 60–61, p. 69 | Appendix A (`L2515–L2525`) | Correctly distinguishes `pdPASS` (`xTaskCreate`) vs `pdTRUE` (`Give`/`Take`/`Receive`). Repo `4a_queues.ino` checks `xQueueReceive(...) == pdPASS` (both equal `1`, so it works, but differs from the guide's rule). | Note in the guide that `pdPASS == pdTRUE == 1`, or align `4a_queues.ino` to `pdTRUE`. |
| p. 67–68 | Part 6 (Timers) | `xTimerStart(ledTimer, 0);` return value (`pdPASS`/`pdFAIL`) is not checked, even though p. 69 Golden Rule says *"Check NULL (objects) / pdPASS (creates, timer start)."* | Check `if (xTimerStart(ledTimer, 0) != pdPASS)` in the example. |
| *(whole doc)* | `L3`, `L16–L29`, `L2607` | `docs/FreeRTOS_Study_Guide.md` uses the **older 1–10 concept numbering** and references `TickZero-FreeRTOS-Single-File.html` (not present in this repo), while the PDF and repo folders use **Parts 0–7**. | Add a banner at the top of `docs/FreeRTOS_Study_Guide.md` marking it as the archived 1–10 edition (or regenerate it from Parts 0–7 later). |
