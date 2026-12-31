# Lab 03b — Traffic Light with Helper Function

Refactors Lab 03 by moving the three `digitalWrite()` calls into a single reusable helper function: `setTrafficLights(green, yellow, red)`.

## Wiring
| LED | ESP32 Pin | Duration |
| :--- | :--- | :---: |
| Green | `GPIO 4` | 3 s |
| Yellow | `GPIO 2` | 1 s |
| Red | `GPIO 5` | 5 s |

## Expected Output
- **Hardware:** Identical to Lab 03 — Green (3 s) → Yellow (1 s) → Red (5 s) continuously.

## Why This Matters
Extracting repetitive hardware updates into a helper function makes the task loop much easier to read, modify, and maintain — especially when adding states (e.g., pedestrian walk, flashing yellow, or fault mode).
