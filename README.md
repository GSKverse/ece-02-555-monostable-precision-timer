# 555 Monostable Timer & Pulse-Width Verifier

**A push-button NE555 one-shot timer, characterised by an Arduino that measures every pulse and keeps running statistics.**

[![Compile firmware](https://github.com/GSKverse/ece-02-555-monostable-precision-timer/actions/workflows/compile.yml/badge.svg)](https://github.com/GSKverse/ece-02-555-monostable-precision-timer/actions/workflows/compile.yml) ![ECE](https://img.shields.io/badge/ECE-project-0f766e) ![NE555](https://img.shields.io/badge/-NE555-1f2937) ![Arduino](https://img.shields.io/badge/-Arduino-00979D) ![C++](https://img.shields.io/badge/-C%2B%2B-00599C) ![License: MIT](https://img.shields.io/badge/license-MIT-green)

![System architecture](docs/architecture.svg)

## Overview

In **monostable mode** the 555 outputs a single pulse of fixed width each time pin 2 is pulled
below ⅓·VCC. This is the basis of debouncers, missing-pulse detectors and delay timers. This
project builds a 5-second one-shot and uses an Arduino to verify it statistically: every pulse is
timed in an interrupt, and the firmware keeps a numerically stable running **mean, standard
deviation, minimum and maximum** (Welford's algorithm). That shows how component tolerance
and temperature affect real timing.

### Key features

- Push-button triggered 5.17 s one-shot (T = 1.1·R·C)
- Interrupt-based pulse-width measurement with ms resolution
- Running mean / σ / min / max using Welford's algorithm
- Percent error vs. theory on LCD and CSV

## Signals

![Animated signal view](docs/signals.svg)

*Animated: a short trigger starts the pulse; C1 charges until ⅔·VCC, then the output falls and C1 is discharged.*

## How it works

A falling edge on **TRIG (pin 2)** below ⅓·VCC sets the internal flip-flop: the output goes HIGH
and the discharge transistor releases C1, which charges through R1. When the capacitor reaches
⅔·VCC, the threshold comparator resets the flip-flop, the output drops, and pin 7 dumps C1.

$$V_C(t) = V_{CC}\left(1 - e^{-t/R_1C_1}\right) \;\Rightarrow\; T = R_1C_1\ln 3 \approx 1.1\,R_1C_1$$

With R1 = 100 kΩ and C1 = 47 µF, **T = 5.17 s**. Electrolytic capacitors are typically ±20 %, so
the verifier's statistics show how far a real build drifts from the ideal and how repeatable it
is from pulse to pulse.

## Hardware

### Bill of materials

| Qty | Component | Purpose |
|---|---|---|
| 1 | NE555 timer IC | One-shot |
| 1 | R1 100 kΩ, R4 10 kΩ, R3 330 Ω | Timing / pull-up / LED |
| 1 | C1 47 µF electrolytic | Timing capacitor |
| 1 | C2 10 nF | CV filter |
| 1 | Tactile push button | Trigger |
| 1 | LED | Pulse indicator |
| 1 | Arduino Uno + 16×2 I²C LCD | Measurement & display |

### Schematic

![Schematic](docs/schematic.svg)

### Wiring

![Wiring diagram](docs/wiring.svg)

<details><summary>Pin map</summary>

| Arduino pin | Module | Module pin |
|---|---|---|
| `D2` | NE555 circuit | OUT (pin 3) |
| `GND` | NE555 circuit | GND |
| `5V` | LCD 16x2 I2C | VCC |
| `GND` | LCD 16x2 I2C | GND |
| `A4` | LCD 16x2 I2C | SDA |
| `A5` | LCD 16x2 I2C | SCL |

</details>

## Firmware


| Sketch | Target | Build size (avr-gcc -Os) |
|---|---|---|
| [`firmware/pulse_verifier/pulse_verifier.ino`](firmware/pulse_verifier/pulse_verifier.ino) | Arduino Uno (ATmega328P) | flash 8634 B (27%), RAM 530 B (26%) |

**Build**

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "LiquidCrystal I2C"
arduino-cli compile --fqbn arduino:avr:uno firmware/pulse_verifier
```

Every push is compiled automatically by GitHub Actions ([`compile.yml`](.github/workflows/compile.yml)).

### Serial output (115200 baud)

```text
pulse,width_ms,theory_ms,error_pct,mean_ms,std_ms
1,5234,5170.0,1.24,5234.0,0.00
2,5231,5170.0,1.18,5232.5,2.12
```

## Verification plan

| Test | Method | Pass criterion |
|---|---|---|
| Pulse width | Trigger 20 times | σ < 1 % of mean |
| Re-trigger behaviour | Press SW1 during an active pulse | Pulse is not extended (non-retriggerable) |
| Theory vs. measured | Measure C1 with an LCR meter | Error explained by measured C1 |

## Roadmap

- [ ] Swap R1 for a potentiometer to make an adjustable delay timer
- [ ] Missing-pulse detector variant (transistor across C1)

## Repository layout

```text
.github/workflows/compile.yml
.gitignore
LICENSE
README.md
docs/architecture.svg
docs/schematic.svg
docs/signals.svg
docs/wiring.svg
firmware/pulse_verifier/pulse_verifier.ino
```

---

**ECE-02 · Electronics & Communication** — ⬅️ Previous: [555 Astable Oscillator & Arduino Frequency Meter](https://github.com/GSKverse/ece-01-555-astable-frequency-meter) · 🏠 [All projects](https://github.com/GSKverse) · Next: [Ultrasonic Parking Assistant](https://github.com/GSKverse/ece-03-ultrasonic-parking-assistant) ➡️


<sub>© 2026 Gudipudi Sravan Kumar · MIT License</sub>
