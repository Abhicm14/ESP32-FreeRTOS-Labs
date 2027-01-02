# ESP32 FreeRTOS Labs

Hands-on FreeRTOS labs for the **ESP32-DevKitC (WROOM-32)** using Arduino IDE. Start with [00_foundation/](00_foundation/README.md) if you are new.

## What You Need

- An ESP32 DevKit board (some labs use an LED + resistor, pushbutton, or DHT11 sensor)
- Arduino IDE 2.x with the **ESP32 Dev Module** board package (`esp32` by Espressif)
- Serial Monitor set to **`115200` baud**

## Basic (`1a`–`6a`)

1. [1a — Task Creation](01_basic/1a_task_creation/README.md)
2. [2a — Context Switch](01_basic/2a_context_switch/README.md)
3. [3a — Priorities & Preemption](01_basic/3a_priorities_and_preemption/README.md)
4. [4a — Queues](01_basic/4a_queues/README.md)
5. [5a — Binary Semaphores](01_basic/5a_semaphores/README.md)
6. [6a — Mutexes](01_basic/6a_mutexes/README.md) *(includes [`6a_mutex_race_demo/`](01_basic/6a_mutexes/6a_mutex_race_demo/README.md))*

## Intermediate (`1b`–`6b`)

1. [1b — Task Parameters](02_intermediate/1b_task_parameters/README.md)
2. [2b — Context Switch Block Points](02_intermediate/2b_context_switch/README.md)
3. [3b — Priority Get & Set](02_intermediate/3b_task_priority_get_set/README.md)
4. [4b — Queue Peek & Waiting](02_intermediate/4b_queue_peek_and_waiting/README.md)
5. [5b — Semaphore Count & Timeout](02_intermediate/5b_semaphore_get_count/README.md)
6. [6b — Mutex Holder & Inheritance](02_intermediate/6b_mutex_holder_and_inheritance/README.md)

## Advanced (`1c`–`6c`)

1. [1c — Core Pinning & Stack Watermark](03_advanced/1c_pinned_core_and_stack_watermark/README.md)
2. [2c — Interrupts & Yield from ISR](03_advanced/2c_interrupts_and_yield_from_isr/README.md)
3. [3c — Max Priorities & Starvation](03_advanced/3c_max_priorities_and_starvation/README.md)
4. [4c — Advanced Queue APIs](03_advanced/4c_queue_advanced_apis/README.md)
5. [5c — Counting Semaphore & ISR](03_advanced/5c_counting_semaphore_and_isr/README.md)
6. [6c — Recursive & Static Mutex](03_advanced/6c_recursive_and_static_mutex/README.md)

See [ROADMAP.md](ROADMAP.md) for test status, extras, timers, projects, practice sets, and guides.
