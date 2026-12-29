# Lab 06 — Mutexes (Protecting Shared Data)

Uses a **mutex** so two competing worker tasks (`Worker 1` and `Worker 2`) can safely increment and print a shared counter without race conditions.

## Hardware
Standalone ESP32-DevKitC (no external wiring — Serial output only).

## Key FreeRTOS APIs
- `xSemaphoreCreateMutex()` — creates a mutex with priority inheritance support (checked for `NULL`)
- `xSemaphoreTake(resourceMutex, pdMS_TO_TICKS(2000)) == pdTRUE` — acquires the lock and verifies success before touching shared data
- `xSemaphoreGive(resourceMutex)` — releases the lock after the critical section

## Expected Serial Output (`115200` baud)
```text
Mutex is Created Successfully
1
2
3
4
```
*(Increments strictly sequentially with no lost counts, two updates per ~500 ms cycle.)*

## How It Works
Only one task can hold `resourceMutex` at a time. Checking `== pdTRUE` ensures a task **never** writes to `sharedCounter` or calls `Give()` if the `Take()` timed out.
