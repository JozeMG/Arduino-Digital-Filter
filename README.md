# Real-Time Digital IIR Filter (Low-Pass / High-Pass) with 12-Bit DAC Output in ARDUINO R4 MINIMA

An Arduino sketch implementing a first-order infinite impulse response (IIR) digital filter with real-time mode selection via push buttons, RGB LED status indication, and 12-bit DAC output.

## Overview

The sketch samples an analog input signal on `A1`, applies a first-order low-pass filter (LPF), high-pass filter (HPF), passthrough, or mute mode depending on button states on `A2` and `A3`, scales the output to prevent saturation, and writes the result to a true DAC pin (`A0`) at a nominal loop period of `50 µs` (`~20 kHz`).

## Hardware & Pinout

* **Board Requirement:** A microcontroller supporting `analogWriteResolution(12)` and a true analog output on `A0` (such as an Arduino Uno R4 Minima).
* **Analog Input (`A1`):** Signal input read via `analogRead(pinEntrada)`.
* **DAC Output (`A0`):** 12-bit analog output (`0–4095`) written via `analogWrite(pinDAC, salidaDAC)`.
* **High-Pass Button (`A2`):** Active-low input using internal pull-up (`INPUT_PULLUP`); wire between `A2` and `GND`.
* **Low-Pass Button (`A3`):** Active-low input using internal pull-up (`INPUT_PULLUP`); wire between `A3` and `GND`.
* **Status LEDs:**
  * `LedR` -> Pin `10`
  * `LedV` -> Pin `11`
  * `LedA` -> Pin `12`

## Filter & Signal Processing Details

### Difference Equation

Both filters use a first-order recursive structure:

$$y[n] = a_0 x[n] + a_1 x[n-1] + b_1 y[n-1]$$

*(Note: In the current implementation, `y_anterior` is updated before applying `ganancia`.)*

### Configured Coefficients

Configured for a `10 kHz` cutoff frequency at a nominal `20 kHz` sample rate (`50 µs` loop delay):

* **Low-Pass Filter (LPF):** `a0_lp = 0.392`, `a1_lp = 0.392`, `b1_lp = 0.216`
* **High-Pass Filter (HPF):** `a0_hp = 0.696`, `a1_hp = -0.696`, `b1_hp = 0.216`
* **Output Gain (`ganancia`):** `0.378` (constrain range `0–4095` for 12-bit DAC)

## Operating Modes

| `A2` (HP Button) | `A3` (LP Button) | Mode | Output Behavior | Pin 10 (`LedR`) | Pin 11 (`LedV`) | Pin 12 (`LedA`) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Pressed (`LOW`) | Released (`HIGH`) | **High-Pass** | Applies HPF (`a0_hp`, `a1_hp`, `b1_hp`) | `HIGH` | `HIGH` | `LOW` |
| Released (`HIGH`) | Pressed (`LOW`) | **Low-Pass** | Applies LPF (`a0_lp`, `a1_lp`, `b1_lp`) | `LOW` | `HIGH` | `HIGH` |
| Pressed (`LOW`) | Pressed (`LOW`) | **Bypass / Passthrough** | `y_actual = x_actual` | `HIGH` | `HIGH` | `HIGH` |
| Released (`HIGH`) | Released (`HIGH`) | **Mute** | `y_actual = 0` | `HIGH` | `LOW` | `LOW` |

## Usage

1. Wire the push buttons to `A2` and `A3` (connecting to `GND` when pressed), the status LEDs to pins `10`, `11`, and `12`, your input signal to `A1`, and your output load/measurement stage to `A0`.
2. Open the sketch in the Arduino IDE and select your 12-bit DAC-capable board.
3. Compile and upload the sketch.
4. Adjust `ganancia` or the filter coefficients in the source file if you change the sampling rate or target cutoff frequency.

## Caveats & Limitations

* **Timing Jitter:** `delayMicroseconds(50)` sets a nominal `50 µs` pause per iteration rather than a hardware timer interrupt, so execution time of `analogRead()`, floating-point math, `digitalWrite()`, and `analogWrite()` shifts the actual sampling frequency below `20 kHz`.
* **DC Bias / Bipolar Signals:** Because `salidaDAC` is clamped to `0–4095`, negative excursions from `a1_hp * x_anterior` or AC-coupled inputs will clip at `0` unless the input is properly biased within the ADC/DAC range.
