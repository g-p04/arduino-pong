# Arduino Pong

2-player Pong game running on an Arduino UNO with a TFT display. Built as part of a school project (GEL Seminar, Q1f, 2023) in a team of four. This repository covers my part: the software architecture and game programming.

## My Contribution

**Role:** Lead Programmer

- Designed and implemented the full game logic (`updateGameState`, `drawDisplay`, `resetGame`)
- Initialized and configured the WaveShare ILI9341 TFT display
- Adapted the Adafruit display libraries to work with the specific display module (the default libraries did not support it out of the box)
- Handled button input with `INPUT_PULLUP` for both players
- Iterated on the code across multiple sessions (03.03., 08.03., 28.04.2023)

## How It Works

Two players sit facing each other. Each controls a paddle using two buttons (up/down). The ball bounces between the paddles — miss it and the opponent scores. The display is oriented landscape via `setRotation(3)`.

**Game loop:**
1. `updateGameState()` — moves the ball, checks paddle and wall collisions, reads button input, updates scores
2. `drawDisplay()` — redraws the full screen each frame (ball, paddles, scores)
3. `resetGame()` — resets ball and paddle positions after a point is scored

## Hardware

| Component | Details |
|---|---|
| Microcontroller | Arduino UNO |
| Display | WaveShare 2inch IPS LCD, 240x320 (ILI9341) |
| Input | 4x push buttons (2 per player) |
| Housing | Custom 3D-printed enclosure |

**Pin mapping:**

| Pin | Function |
|---|---|
| 7 | TFT DC |
| 8 | TFT RST |
| 10 | TFT CS |
| 4 | Left player — up |
| 2 | Left player — down |
| A1 | Right player — up |
| A3 | Right player — down |

## Libraries

- [`Adafruit_ILI9341`](https://github.com/adafruit/Adafruit_ILI9341)
- [`Adafruit_GFX`](https://github.com/adafruit/Adafruit-GFX-Library)

Install via Arduino Library Manager or clone into your `libraries/` folder.

## Known Issues

- Screen flickers on fast ball movement — `fillRect` redraws the entire background each frame. A delta/dirty-rect approach would fix this.
- Score display position is off for the bottom player (cursor Y calculation bug in `drawDisplay`).
