# Lab 04 — Queues (Producer / Consumer)

Passes integer values safely from a **producer task** to a **consumer task** using a FreeRTOS queue.

## Hardware
Standalone ESP32-DevKitC (no external wiring — Serial output only).

## Key FreeRTOS APIs
- `xQueueCreate(5, sizeof(int))` — creates a queue holding up to 5 integers (checked for `NULL`)
- `xQueueSend(dataQueue, &value, portMAX_DELAY)` — sends a copy of `value`
- `xQueueReceive(dataQueue, &received, portMAX_DELAY)` — blocks with 0% CPU until an item arrives

## Expected Serial Output (`115200` baud)
```text
Queue is Created Successfully
Received : 0
Received : 1
Received : 2
Received : 3
```
*(One new number every 1 second.)*

## How It Works
Using `portMAX_DELAY` prevents busy-waiting in `vConsumerTask` so the scheduler only wakes it when `vProducerTask` pushes a new item. Queues copy data by value, avoiding shared-variable race conditions.
