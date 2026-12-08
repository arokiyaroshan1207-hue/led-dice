# Digital LED Dice (Arduino Uno)

A 7-LED digital dice simulator built in C for Arduino Uno (compatible with **Wokwi** and **Tinkercad Circuits**), featuring:
- Standard C random number generation (`srand()` / `rand()` from `<stdlib.h>`) seeded with floating analog noise (`A0`) + button-press microsecond timing (`micros()`).
- 7 LEDs arranged in a classic 3×3 dice pattern driven by a 7-bit bitmask lookup table (`DICE_PATTERNS`).
- Debounced push button (`INPUT_PULLUP`) for single-roll-per-press behavior.
- Piezo buzzer sound feedback for startup check, rolling ticks, and final face chime.

## Simulation Output
![Wokwi LED Dice Simulation](assets/wokwi-simulation.jpg)

## Files
- `led_dice.ino` — Complete C/Arduino source code.
- `diagram.json` — Ready-to-run Wokwi circuit diagram with the 7 LEDs positioned in a dice layout.
- `assets/wokwi-simulation.jpg` — Wokwi simulation output screenshot.

## Pinout & Wiring

### 7-LED Dice Layout
```text
(TL: D2)   [   ]   (TR: D6)
(ML: D3)  (C: D5)  (MR: D7)
(BL: D4)   [   ]   (BR: D8)
```

| Component | Position / Function | Arduino Uno Pin | Other Side |
| :--- | :--- | :--- | :--- |
| LED 1 (with 220 Ω resistor) | Top-Left (`TL`) | `D2` | `GND` |
| LED 2 (with 220 Ω resistor) | Middle-Left (`ML`) | `D3` | `GND` |
| LED 3 (with 220 Ω resistor) | Bottom-Left (`BL`) | `D4` | `GND` |
| LED 4 (with 220 Ω resistor) | Center (`C`) | `D5` | `GND` |
| LED 5 (with 220 Ω resistor) | Top-Right (`TR`) | `D6` | `GND` |
| LED 6 (with 220 Ω resistor) | Middle-Right (`MR`) | `D7` | `GND` |
| LED 7 (with 220 Ω resistor) | Bottom-Right (`BR`) | `D8` | `GND` |
| Push Button | Roll Trigger | `D9` | `GND` |
| Piezo Buzzer | Sound Feedback | `D10` (`+`) | `GND` (`-`) |

## Running in Wokwi
1. Create a new **Arduino Uno** project at [wokwi.com](https://wokwi.com).
2. Paste the contents of `led_dice.ino` into the code tab (`sketch.ino`).
3. Paste the contents of `diagram.json` into the `diagram.json` tab.
4. Click **Start Simulation** and press the green **ROLL** button.

## Running in Tinkercad Circuits
1. Create a new circuit in Tinkercad and add an **Arduino Uno R3**, **7 LEDs**, **7 × 220 Ω resistors**, **1 Pushbutton**, and **1 Piezo**.
2. Wire each LED anode through a 220 Ω resistor to pins `D2`–`D8` according to the table above, and connect all LED cathodes to `GND`.
3. Wire one side of the pushbutton to `D9` and the opposite/diagonal pin to `GND`.
4. Wire the piezo positive terminal to `D10` and negative terminal to `GND`.
5. Open **Code → Text**, paste `led_dice.ino`, and click **Start Simulation**.

