# Lab 05 — Binary Semaphores

Uses a **binary semaphore** to synchronize a **Giver task** and a **Taker task** (event signaling, no data payload).

## Hardware
Standalone ESP32-DevKitC (no external wiring — Serial output only).

## Key FreeRTOS APIs
- `xSemaphoreCreateBinary()` — creates an empty binary semaphore (checked for `NULL`)
- `xSemaphoreGive(syncSem)` — signals the event every 1 s
- `xSemaphoreTake(syncSem, portMAX_DELAY)` — blocks until signaled

## Expected Serial Output (`115200` baud)
```text
Semaphore Created Successfully
Event signaled
Event signaled
Event signaled
```
*(`Event signaled` repeats every 1 second. Optional: add `Serial.println()` inside `vGiverTask` to print both sides of the handshake.)*

## How It Works
Unlike a queue, a binary semaphore carries **no data** — only a signal (empty `0` or available `1`). A task blocked on `Take` uses 0% CPU until another task (or an ISR in Advanced labs) calls `Give`.
