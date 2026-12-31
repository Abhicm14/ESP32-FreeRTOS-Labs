# Study Guide Audit (`PDF` & `docs/FreeRTOS_Study_Guide.md`)

Audits [`resources/FreeRTOS_10_Concepts_Study_Guide.pdf`](resources/FreeRTOS_10_Concepts_Study_Guide.pdf) (71 pages, Parts 0–7) and [`docs/FreeRTOS_Study_Guide.md`](docs/FreeRTOS_Study_Guide.md) (archived earlier 1–10 edition) against the repository sketches and **ESP32 dual-core FreeRTOS** behavior.

> **Update status:** A **copy** of the study guide DOCX was patched (original untouched) and re-exported to [`resources/FreeRTOS_10_Concepts_Study_Guide.pdf`](resources/FreeRTOS_10_Concepts_Study_Guide.pdf) (**71 pages**, visually checked). Matching fixes + an archived-edition banner were applied to `docs/FreeRTOS_Study_Guide.md`.
>
> **Compile & hardware status:** All **10** modified code examples (Section 5) and all **19** standalone PDF examples previously marked uncompiled/syntax-checked (Section 6) compiled cleanly with **Arduino-ESP32 `3.3.12`** (`esp32:esp32:esp32`). **No physical hardware test is claimed.**
>
> **All 24 audit items are Fixed** (the warning beside the PDF link in `README.md` has been removed).

---

## 1. Dual-Core Behavior & Task Pinning

| PDF Page | MD Section / Line | Problem | Fix Applied | Status |
| :--- | :--- | :--- | :--- | :---: |
| p. 4–5 | Concept 1 Adv (`L195–L211`) | Uses unpinned `xTaskCreate()`, yet Hands-On says *"Check: tasks pinned to different cores print different numbers."* | Pinned `TEMP` to Core `0` and `LOG` to Core `1` via `xTaskCreatePinnedToCore()`. | **Fixed** |
| p. 22 | Concept 5 Basic (`L929–L932`) | **2a Context Switch** Hands-On didn't mention core pinning or equal-priority shared-tick ordering. | Updated Hands-On to pin both tasks to Core `1` and note print order on shared ticks (`0/300 ms`) is not guaranteed. | **Fixed** |
| p. 23–24 | Concept 6 Basic (`L1127–L1151`) | **3a Priorities & Preemption** used unpinned `xTaskCreate()` for priority `2` vs `1`. | Updated skeleton lines to `xTaskCreatePinnedToCore(..., 1)` with `2048`-byte stacks. | **Fixed** |
| p. 34–35 | Concept 5 Int (`L1002–L1003`) | **2b Context Switch** used unpinned `xTaskCreate()` at equal priority `1`. | Pinned both to Core `1` and raised `DISPLAY` priority to `2` (`> SENSOR` priority `1`). | **Fixed** |
| p. 37 | Concept 6 Int (`L1230–L1231`) | **3b Priority Get/Set** created `SIM` and `CONTROL` unpinned. | Pinned both tasks to Core `1`. | **Fixed** |
| p. 44–45 | Concept 9 Int (`L2102–L2103`) | **6b Mutex** created `SENSOR` and `ALARM` unpinned and called `Serial.print()` inside the mutex lock. | Pinned both to Core `1`; copied `tempC`/`humPct` to locals under the lock and unlocked **before** calling `Serial.print()`. | **Fixed** |
| p. 48–49 | Concept 5 Adv (`L1099–L1101`) | `taskYIELD()` Hands-On used unpinned equal-priority tasks. | Updated Hands-On to pin both tasks to Core `1`. *(Cosmetic PDF note: line on p. 49 inherited blue run styling.)* | **Fixed** |
| p. 50–51 | Concept 6 Adv (`L1310–L1311`) | Unpinned starvation demo claimed removing delay freezes `HEART`; also used `configMAX_PRIORITIES - 1` (`24`). | Code pinned both to Core `1` using priority `3` vs `1` with warning, status note updated, **and** p. 50 `Scenario:` (and MD `L1282`) updated to match priority `3` vs `1` on Core `1`. | **Fixed** |

---

## 2. Stack Sizes in Bytes & Watermark Units

| PDF Page | MD Section / Line | Problem | Fix Applied | Status |
| :--- | :--- | :--- | :--- | :---: |
| p. 20 | Concept 4 Basic (`L694`) | **1a** used `1024` bytes for `vLedTask`. | Raised to `2048` bytes with `// stack in bytes (not words)` comment. | **Fixed** |
| p. 23 | Concept 6 Basic (`L1132`) | **3a** skeleton used `1024` bytes for `vLedTask`. | Raised to `2048` bytes (bytes noted). | **Fixed** |
| p. 31 | Concept 4 Int (`L754–L755`) | **1b** skeleton used `1024` bytes with no unit reminder. | Added `// bytes; use 2048 if adding Serial` comment on both lines. | **Fixed** |
| p. 51 | Concept 6 Adv (`L1311`) | `HEART` called `Serial.println("alive")` with only `1024` bytes. | Raised `HEART` stack to `2048` bytes (comment notes bytes for `Serial`). | **Fixed** |
| p. 19, p. 70 | Concept 4 Basic (`L669`) | PDF stated bytes on p. 19/p. 70, but examples didn't repeat the reminder. | Added bytes reminders to `1a`, `1b`, `3a`, and `3c` examples (and repo basic labs on `fix/batch-a-accuracy`). | **Fixed** |
| p. 46–47 | Concept 4 Adv (`L823`, `L858`) | `uxTaskGetStackHighWaterMark(NULL)` returns bytes on ESP32 Arduino (`portmacro.h` lines 88 & 91 in `esp32-libs/3.3.12`: `typedef uint8_t StackType_t;`), not universally across all FreeRTOS ports. | Added note explaining `StackType_t` is `uint8_t` on ESP32 Arduino, whereas upstream FreeRTOS ports return words. | **Fixed** |

---

## 3. Priorities & Scheduling

| PDF Page | MD Section / Line | Problem | Fix Applied | Status |
| :--- | :--- | :--- | :--- | :---: |
| p. 23 | Concept 6 Basic (`L1123`) | Omitted round-robin time slicing (`configUSE_PREEMPTION == 1`, `configUSE_TIME_SLICING == 1` in `esp32-libs/3.3.12` `FreeRTOSConfig.h` lines 86 & 94). | Updated bullet to explain tick-based time slicing alongside block/yield points. | **Fixed** |
| p. 50–51 | Concept 6 Adv (`L1269`, `L1310`) | Hogging `configMAX_PRIORITIES - 1` (`24`, from `FreeRTOSConfig.h` line 93: `25`) can starve system tasks / trip TWDT. | Changed p. 50 skeleton line (and MD `L1269`), p. 50 `Scenario:`, and p. 51 code to priority `3` vs `1` pinned to Core `1`; added warning in code comment and status line. | **Fixed** |
| p. 65–66 | Concept 5 Adv (`L1060–L1083`), Part 6 | Button ISR examples omitted mechanical switch bounce warning. | Added `// debounce real buttons in HW/SW` comment to both `attachInterrupt()` calls. | **Fixed** |

---

## 4. Syntax Errors, Logic Caveats & Repo Drift

| PDF Page | MD Section / Line | Problem | Fix Applied | Status |
| :--- | :--- | :--- | :--- | :---: |
| **p. 58** | Concept 9 Adv (`L2176`) | **Compile error on PDF p. 58:** `Serial.print" hum=");` missing `(`. *(Note: `docs/FreeRTOS_Study_Guide.md` already had `(`.)* | Fixed to `Serial.print(" hum=");` on PDF p. 58. | **Fixed** |
| p. 1 | `L14` | Scope note vaguely said *"checked for simulator/host behavior"*. | Updated PDF p. 1 and MD scope note to state updated sketches were compiled with Arduino-ESP32 `3.3.12` with no hardware run claimed. | **Fixed** |
| p. 29–30 | Concept 9 Basic (`L1975–L1988`) | Uses placeholder `readTemp()`, `readHum()`, `print()`. | Labeled clearly as a pseudocode sketch pointing to `01_basic/6a_mutexes/` for a runnable demo. | **Fixed** |
| p. 42–43 | Concept 8 Int (`L1790–L1815`) | `sharedTemp` written/read without a mutex (relies strictly on binary semaphore + 2 s wait). | Updated status note warning it is safe only because producer waits `2000 ms`, and recommending a queue or mutex. | **Fixed** |
| p. 60–61, p. 69 | Appendix A (`L2515–L2525`) | Didn't note `pdPASS == pdTRUE == 1` (relevant to `4a_queues.ino`). | Added parenthetical note under Appendix A clarifying both equal `1` and `pdTRUE` is convention for Receive/Take/Give. | **Fixed** |
| p. 67–68 | Part 6 (Timers) | `xTimerStart(ledTimer, 0);` return value wasn't checked. | Added `Serial.begin(115200);` to `setup()` on p. 67 and checked `if (xTimerStart(ledTimer, 0) != pdPASS) { Serial.println("Timer start failed"); }` on p. 68 (re-compiled cleanly). | **Fixed** |
| *(whole doc)* | `L3`, `L16–L29`, `L2607` | `docs/FreeRTOS_Study_Guide.md` uses older 1–10 numbering and mentions `TickZero-FreeRTOS-Single-File.html` (not in repo). | Added **Archived Earlier Edition (1–10 Concept Order)** banner at the top linking to the current Parts 0–7 PDF. | **Fixed** |

---

## 5. Compile Verification of Modified Guide Examples (`arduino-cli`, `esp32:esp32` `3.3.12`)

All 10 modified full code examples compiled with `--fqbn esp32:esp32:esp32` (`exit 0`; **not tested on hardware**):

| Temp Sketch | Concept | Result | Flash | RAM |
| :--- | :--- | :---: | :---: | :---: |
| `ex01_core_pin` | Concept 1 Adv (`TEMP` c0, `LOG` c1) | PASS | 269,204 B (20%) | 22,116 B (6%) |
| `ex02_1a_led` | Concept 1a (`2048` bytes) | PASS | 257,724 B (19%) | 22,100 B (6%) |
| `ex03_2b_queue_switch` | Concept 2b (Core 1, prio `2 > 1`) | PASS | 269,788 B (20%) | 22,116 B (6%) |
| `ex04_3b_prio_get_set` | Concept 3b (Core 1) | PASS | 269,148 B (20%) | 22,116 B (6%) |
| `ex05_5b_timed_sem` | Concept 5b (timed binary sem) | PASS | 269,884 B (20%) | 22,124 B (6%) |
| `ex06_6b_mutex_copy` | Concept 6b (copy + unlock before `Serial`) | PASS | 269,912 B (20%) | 22,124 B (6%) |
| `ex07_2c_button_isr` | Concept 2c / Part 6 (button ISR) | PASS | 273,652 B (20%) | 22,604 B (6%) |
| `ex08_3c_starvation` | Concept 3c (Core 1, prio `3` vs `1`, `2048` B) | PASS | 269,324 B (20%) | 22,116 B (6%) |
| `ex09_6c_recursive_mutex` | Concept 6c (`Serial.print(" hum=");`) | PASS | 269,836 B (20%) | 22,124 B (6%) |
| `ex10_part6_timer` | Part 6 Timer (matches PDF p. 67–68 with `Serial.begin(115200)`) | PASS | 272,040 B (20%) | 22,116 B (6%) |

*(2-line skeleton snippets `1b` and `3a` are not standalone programs and were not compiled separately.)*

---

## 6. Compile Verification of 19 Standalone PDF Examples (`arduino-cli`, `esp32:esp32` `3.3.12`)

All **19** standalone examples previously marked "not compiled here" or "host syntax-checked only" compiled cleanly with `--fqbn esp32:esp32:esp32` (`TOTAL_SKETCHES=19 FAILS=0`; **not tested on hardware**):

| Temp Sketch | PDF Example | Result | Flash | RAM |
| :--- | :--- | :---: | :---: | :---: |
| `pdf_ex01_p98` | Concept 1 — Superloop reference | PASS | 269,496 B (20%) | 22,116 B (6%) |
| `pdf_ex02_p139` | Concept 1 — Core ID (`vPrintTask`) | PASS | 269,204 B (20%) | 22,116 B (6%) |
| `pdf_ex04_p233` | Concept 2 — `vTaskDelayUntil` sampler | PASS | 269,936 B (20%) | 22,116 B (6%) |
| `pdf_ex05_p276` | Concept 2 — Uptime task | PASS | 269,108 B (20%) | 22,116 B (6%) |
| `pdf_ex06_p371` | Concept 3 — Suspend / resume | PASS | 269,564 B (20%) | 22,116 B (6%) |
| `pdf_ex07_p421` | Concept 3 — `eTaskGetState` | PASS | 269,524 B (20%) | 22,116 B (6%) |
| `pdf_ex09_p517` | Concept 4 — Period ticks | PASS | 269,392 B (20%) | 22,116 B (6%) |
| `pdf_ex10_p574` | Concept 4 — Compute timing | PASS | 269,188 B (20%) | 22,116 B (6%) |
| `pdf_ex11_p625` | Concept 1a — `vLedTask` (`2048` B) | PASS | 257,724 B (19%) | 22,100 B (6%) |
| `pdf_ex15_p965` | Concept 1b — Two buttons | PASS | 271,996 B (20%) | 22,116 B (6%) |
| `pdf_ex16_p1024` | Concept 2b — Queue switch | PASS | 269,788 B (20%) | 22,116 B (6%) |
| `pdf_ex17_p1097` | Concept 3b — Priority get / set | PASS | 269,148 B (20%) | 22,116 B (6%) |
| `pdf_ex18_p1178` | Concept 4b — Queue peek | PASS | 270,212 B (20%) | 22,116 B (6%) |
| `pdf_ex19_p1323` | Concept 6b — Mutex copy-before-print | PASS | 269,912 B (20%) | 22,124 B (6%) |
| `pdf_ex20_p1374` | Concept 1c — Core pin + watermark | PASS | 269,580 B (20%) | 22,116 B (6%) |
| `pdf_ex21_p1432` | Concept 2c — Button ISR | PASS | 273,652 B (20%) | 22,604 B (6%) |
| `pdf_ex22_p1579` | Concept 4c — Static queue overwrite | PASS | 269,812 B (20%) | 22,212 B (6%) |
| `pdf_ex23_p1648` | Concept 5c — Counting semaphore | PASS | 269,412 B (20%) | 22,116 B (6%) |
| `pdf_ex24_p1731` | Concept 6c — Recursive mutex | PASS | 269,836 B (20%) | 22,124 B (6%) |

*(The 5 incomplete code fragments — not standalone programs — were skipped.)*
