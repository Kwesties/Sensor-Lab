# Design and Characterisation of a Copper-Tape Capacitive Liquid-Level Sensor

**Course:** Sensors & Actuators
**Date:** 19 June 2026

**Authors:**

| Name | Student number |
|------|----------------|
| Jochem Kerssies | 445566 |
| _[group member 2]_ | _[student number]_ |
| _[group member 3]_ | _[student number]_ |

---

## Abstract

This report documents the design, fabrication, and experimental characterisation
of capacitive liquid-level sensors built from copper tape and read with a Texas
Instruments FDC1004 capacitance-to-digital converter via an Arduino Uno. Two
sensors with different electrode widths (wide and thin strips) were built and
tested both outside and inside the container. Capacitance was streamed as CSV
over serial and analysed in a spreadsheet to determine the sensor's static
characteristics. A full calibration of the wide-strip / outside configuration
against a ruler ground truth (11 levels, 3 repetitions, baseline-subtracted)
yielded an approximately linear response with sensitivity **S ≈ 0.41 mpF/mm**,
**R² = 0.95**, an output span of **≈ 29 mpF** over a 0–67 mm range, an average
deviation from the ruler of **≈ 4.1 mm**, repeatability within **±0.8 mpF**, and an
estimated resolution of **≈ 2 mm**. The response shows mild concave-down curvature
(non-linearity ≈ 14 % of span), and sensitivity rises markedly when the electrodes
are placed inside the liquid.

---

## 1. Introduction

A capacitive level sensor exploits the fact that a liquid changes the capacitance
between two electrodes. As the liquid rises between (or alongside) the electrodes,
the higher permittivity of the liquid relative to air increases the measured
capacitance. Because the capacitance varies approximately linearly with liquid
height, the device can be calibrated to read level directly.

This experiment uses electrodes made from **copper tape** laminated in plastic
sheets, mounted on a container. The plates form a parallel-plate-like structure
whose capacitance is measured by an **FDC1004** capacitance-to-digital converter
on a ProtoCentral breakout board, read by an **Arduino Uno** over I2C.

### Objectives

- Understand capacitance and its dependence on electrode geometry and dielectric.
- Design and build simple copper-tape capacitive level sensors.
- Measure and interpret capacitance changes due to varying liquid level and
  geometry (electrode width, sensor placement, container size).
- Analyse the sensitivity, linearity, and limitations of the self-made sensors.

---

## 2. Theory

For an ideal parallel-plate capacitor:

```
C = ε₀ · εr · A / d
```

where `ε₀` is the permittivity of free space, `εr` the relative permittivity of
the dielectric between the plates, `A` the overlapping plate area, and `d` the
plate separation.

In this sensor the dielectric between (or near) the electrodes is partly air and
partly liquid. As the liquid level rises, the effective relative permittivity
seen by the electrodes increases (water `εr ≈ 80` versus air `εr ≈ 1`), raising
the measured capacitance. Over the working range the relationship between
capacitance and liquid height is approximately linear:

```
C(h) = S · h + C₀
```

where `S` is the sensitivity (slope, pF per unit height) and `C₀` the baseline
capacitance at zero level.

**Electrode-width trade-off:** wider electrodes increase the overlapping area `A`
and therefore the absolute capacitance, which can improve signal-to-noise. However
a larger baseline capacitance can reduce *relative* sensitivity to small level
changes and increase fringing effects. This experiment compares two electrode
widths to observe this trade-off.

All capacitance readings reported below are **baseline-subtracted (tared)** values
— i.e. the increase above the empty-container baseline of ≈ 1.6 pF — so they
isolate the contribution of the liquid. Readings are in the millipicofarad (mpF)
range, where 1 mpF = 0.001 pF.

Two electrode widths were used: **wide strips 25 mm** and **thin strips 12.5 mm**,
both **90 mm tall**. The electrode separation `d` differed between configurations:
40 mm for the outside-mounted sensors and 20–27 mm for the inside-mounted sensors
(see §5.1).

---

## 3. Materials and Equipment

| Item | Model / Specification |
|------|------------------------|
| Microcontroller | Arduino Uno (ATmega328P, 16 MHz, 8-bit AVR) |
| Capacitance-to-digital converter | Texas Instruments **FDC1004** on ProtoCentral breakout |
| Interface | I2C (100 kHz), 5 V |
| Multimeter | Not used — capacitance was read directly by the FDC1004 |
| Copper-tape electrodes | Strips cut to **25 mm** (wide) and **12.5 mm** (thin), both **90 mm** tall |
| Laminating sheets + laminator | Standard laminating pouches + thermal laminator (model not recorded) |
| Container | Cylinder, ⌀ 32 mm × 75 mm high |
| Ruler (ground truth) | 1 mm resolution |
| Test liquid | Water |

---

## 4. Method

### 4.1 Sensor fabrication

Two sets of electrodes were cut from copper tape and laminated between plastic
sheets for insulation and durability. The wide strips are **25 mm** wide and the
thin strips **12.5 mm**, both **90 mm tall**. Each sensor has two electrodes; the
gap between them forms the sensing region (`d` = 20–40 mm depending on
configuration, §5.1).

### 4.2 Wiring

The FDC1004 breakout is connected to the Arduino Uno as follows (sensor on the
**CIN1 / channel 1** input):

| FDC1004 pin | Arduino Uno pin | Purpose |
|-------------|-----------------|---------|
| VCC | 5V | Power |
| GND | GND | Ground |
| SDA | A4 | I2C data |
| SCL | A5 | I2C clock |
| CIN1 | Sensor terminal 2 | Capacitive input |
| (sensor terminal 1) | GND | Sensor ground |

### 4.3 Firmware and data capture

The Arduino runs the firmware in **Appendix A**. It initialises the FDC1004 at a
100 Hz internal sample rate and streams readings as CSV
(`time_ms,capacitance_pf,avg20_pf`) over the serial port at **115200 baud**, one
sample roughly every 250 ms. The third column is a running average of the last 20
(tared) samples, which smooths the mpF-scale noise during calibration. Two serial
commands are available:

- `z` — tare/zero: use the current reading as the baseline (manual step D2a, zero
  calibration with an empty tank). Subsequent rows are relative to it.
- `r` — reset the baseline to 0 (stream raw picofarads again).

CSV lines were captured from the serial monitor and pasted into a spreadsheet for
analysis. On-device level math is intentionally omitted; all calibration and
static-characteristic analysis is done in the spreadsheet, per the lab manual.

### 4.4 Experimental measurements

1. **Baseline:** record capacitance with an empty container and measure the
   electrode separation `d`.
2. **Three levels:** measure capacitance at minimum, half-full, and maximum levels.
3. **Variations** (one parameter changed at a time):
   - Sensor placement: inside vs. outside the container.
   - Container size: larger or smaller container.
   - Electrode size: the two electrode widths.

### 4.5 Calibration

The container was emptied and tared (`z`). It was then filled in **10 equally
spaced levels**. At each level the ruler height and streamed capacitance were
recorded, and the procedure was **repeated 3 times**, giving **30 data points**.
Capacitance was plotted against ruler level, a linear trend line and equation were
fitted, and the static characteristics were computed.

---

## 5. Results

All capacitance values are baseline-subtracted (tared). Raw data is in
`docs/Measurements.xlsx` (Sheet1 = baseline + three-level configurations,
Sheet2 = full calibration of the wide-strip / outside sensor).

### 5.1 Baseline and electrode separation

| Configuration | Baseline (pF) | Separation `d` (mm) |
|---------------|---------------|---------------------|
| Wide strips — outside | 1.62 | 40 |
| Thin strips — outside | 1.61 | 40 |
| Wide strips — inside | 1.70 | 20 |
| Thin strips — inside | 1.76 | 27 |

The empty container reads ≈ 1.6–1.8 pF in every configuration; the liquid adds
only tens of mpF on top of this, hence the use of the tared output.

### 5.2 Three-level measurements (wide strips — outside)

| Level | Volume (ml) | Ruler height (mm) | Capacitance (mpF) |
|-------|-------------|-------------------|-------------------|
| Empty | 0 | 0 | 0 |
| Half | 27 | 33.57 | 26.5 |
| Full | 54 | 67.14 | 53.0 |

### 5.3 Placement variation (outside vs. inside)

Same electrode set, mounted outside vs. inside the container wall. Moving the
electrodes inside roughly **doubles** the capacitance change per mm of height.

| Electrode | Placement | `d` (mm) | Half: height / cap | Full: height / cap |
|-----------|-----------|----------|--------------------|--------------------|
| Wide | Outside | 40 | 33.57 mm / 26.5 mpF | 67.14 mm / 53.0 mpF |
| Wide | Inside | 20 | 2.49 mm / 50.0 mpF | 4.97 mm / 70.0 mpF |
| Thin | Outside | 40 | 27.35 mm / 16.0 mpF | 54.71 mm / 35.0 mpF |
| Thin | Inside | 27 | 10.57 mm / 39.0 mpF | 21.14 mm / 59.0 mpF |

### 5.4 Electrode-size variation (wide vs. thin strips, outside)

At comparable liquid heights the wide strips give a larger capacitance change than
the thin strips, confirming that wider electrodes increase the sensed capacitance.

| Electrode width | Half: height / cap | Full: height / cap |
|-----------------|--------------------|--------------------|
| Wide strips | 33.57 mm / 26.5 mpF | 67.14 mm / 53.0 mpF |
| Thin strips | 27.35 mm / 16.0 mpF | 54.71 mm / 35.0 mpF |

### 5.5 Calibration data — wide strips / outside (11 levels × 3 repetitions)

Baseline 1.687 pF, `d` = 40 mm. Capacitance values are tared, in mpF.

| Level # | Volume (ml) | Ruler height (mm) | Rep 1 | Rep 2 | Rep 3 | Mean (mpF) |
|---------|-------------|-------------------|-------|-------|-------|-----------|
| 1 | 0  | 0.00  | 0.0  | −2.0 | −1.0 | −1.00 |
| 2 | 5  | 6.22  | 5.5  | 6.0  | 2.8  | 4.77  |
| 3 | 11 | 13.68 | 8.4  | 10.4 | 7.9  | 8.90  |
| 4 | 16 | 19.89 | 12.2 | 13.5 | 10.7 | 12.13 |
| 5 | 22 | 27.35 | 16.6 | 16.1 | 17.0 | 16.57 |
| 6 | 27 | 33.57 | 19.0 | 19.1 | 19.4 | 19.17 |
| 7 | 32 | 39.79 | 21.0 | 21.2 | 21.1 | 21.10 |
| 8 | 38 | 47.25 | 23.5 | 21.7 | 23.8 | 23.00 |
| 9 | 43 | 53.47 | 25.4 | 23.1 | 24.5 | 24.33 |
| 10 | 49 | 60.93 | 26.0 | 25.5 | 26.4 | 25.97 |
| 11 | 54 | 67.14 | 27.3 | 28.0 | 28.4 | 27.90 |

### 5.6 Calibration graph

![Capacitance vs. liquid level — wide strips / outside](graph.png)

*Capacitance (tared, pF) vs. liquid height (mm) for the wide-strip / outside
sensor, with linear trend line.* Linear least-squares fit of the level means
(`SLOPE`/`INTERCEPT`/`RSQ`):

```
C(h) = 0.407·h + 2.95   (mpF, h in mm),   R² = 0.950
```

---

## 6. Analysis and Calculations

Computed in `docs/Measurements.xlsx` (Sheet2) with native Excel formulas from the
wide-strip / outside calibration (§5.5), via a linear least-squares fit of the
level means `C(h) = S·h + C₀` (`SLOPE`/`INTERCEPT`/`RSQ`).

- **Sensitivity** `S` — slope of the calibration line.
  **S = 0.407 mpF/mm** (= 4.07 × 10⁻⁴ pF/mm); intercept C₀ = +2.95 mpF.

- **Linearity** — maximum residual of the level means from the best-fit line, as a
  percentage of output span: **non-linearity = 13.66 % of span**, **R² = 0.950**.
  The residuals are systematic (concave-down), so the deviation is curvature, not
  random scatter.

- **Range** — **0 to 67.14 mm** (0–54 ml).

- **Span** — **67.14 mm** in level; corresponding output span = **28.9 mpF**
  (−1.0 to +27.9 mpF).

- **Accuracy** — each reading inverted back to a height through the fit
  `(C − C₀)/S` and compared with the ruler; mean absolute deviation =
  **4.13 mm** over the range.

- **Precision / Repeatability** — spread of the 3 repetitions per level.
  Max spread = **3.2 mpF** (at 6.2 mm); pooled standard deviation = **0.82 mpF**
  (≈ ±2 mm in level terms).

- **Resolution** — smallest distinguishable level change = noise / sensitivity =
  0.82 mpF / 0.407 mpF/mm ≈ **2.0 mm**.

---

## 7. Discussion

**Linearity.** Capacitance increases monotonically with level and is well
described by a straight line (R² = 0.95), confirming the theory of §2. The fit is
not perfect: the response is slightly concave-down — sensitivity is highest at low
levels and tapers off as the tank fills — giving ≈ 14 % non-linearity over the
span. This is consistent with fringing-field effects and the non-uniform coupling
of a copper-tape sensor that is not a true uniform parallel-plate capacitor.

**Electrode-width trade-off.** The wide strips produced a larger capacitance change
than the thin strips at the same liquid height (e.g. full: 53.0 mpF wide vs.
35.0 mpF thin, both outside, §5.4). Wider electrodes increase the overlapping area
`A` and therefore both the baseline and the absolute signal, improving
signal-to-noise. The baselines were otherwise similar (≈ 1.6 pF), so for this
container the wide strips are the better choice.

**Placement.** Mounting the electrodes **inside** the container dramatically
increases sensitivity per mm: the wide-inside sensor reached 70 mpF at only ≈ 5 mm
of height, versus 53 mpF at ≈ 67 mm outside (§5.3). With the electrodes in direct
contact the high permittivity of water (εr ≈ 80) dominates the gap instead of being
attenuated by the container wall, so far more capacitance is developed per unit
height. The trade-off is a much smaller measurable height range.

**Error sources.** Fringing fields and the curved geometry (non-ideal parallel
plates); the very small signal (tens of mpF on a ≈ 1.6 pF baseline), making the
reading sensitive to parasitic/cable capacitance, hand proximity, and FDC1004
noise; meniscus and ruler-reading error in the ground truth; air gaps/wrinkles in
the lamination; and temperature drift. The largest single-level repetition spread
(3.2 mpF at the lowest non-zero level) is comparable to the signal itself there,
which is why the running-average output (§4.3) was added to stabilise readings.

**Limitations.** A self-made copper-tape sensor works as a relative level
indicator but is noisy at the mpF scale and only piecewise-linear. A commercial
level sensor would offer better linearity, shielding, and temperature compensation.
The optional container-size variation was not performed in this experiment.

---

## 8. Conclusion

The copper-tape capacitive sensors met the experiment's objectives: they produce a
repeatable, monotonic, approximately linear capacitance-vs-level response. The
characterised wide-strip / outside sensor achieved a sensitivity of 0.41 mpF/mm
over a 0–67 mm range with R² = 0.95 (≈ 14 % non-linearity), an average deviation
from the ruler of ≈ 4.1 mm, a repeatability of ±0.8 mpF, and a resolution of
≈ 2 mm. Wider electrodes increased the signal, and
placing the electrodes inside the container greatly increased sensitivity at the
cost of range. The main limitation is the very small signal (tens of mpF on a
≈ 1.6 pF baseline), which makes the sensor susceptible to noise and parasitic
capacitance and is responsible for the residual non-linearity.

---

## 9. References

1. Lab Manual — Capacitive Level Sensor (`docs/Lab Manual.pdf`).
2. Texas Instruments, *FDC1004 4-Channel Capacitance-to-Digital Converter*, datasheet.
3. ProtoCentral FDC1004 Capacitive Sensor Arduino Library —
   https://github.com/Protocentral/ProtoCentral_fdc1004_breakout
4. Arduino Uno (ATmega328P) documentation — https://docs.arduino.cc

---

## Appendix A — Arduino Firmware (`src/main.cpp`)

```cpp
/*
 * Capacitive level sensor firmware
 * -------------------------------------------------------------------------
 * Reads a TI FDC1004 capacitance-to-digital converter (ProtoCentral breakout)
 * over I2C and streams capacitance as CSV over the serial port. The CSV is
 * meant to be pasted into Excel for the calibration / static-characteristic
 * analysis described in the lab manual (docs/Lab Manual.pdf, section D).
 *
 * Wiring (Arduino Uno, per manual table -- sensor is on CIN1 = channel 1):
 *   FDC1004 VCC  -> 5V
 *   FDC1004 GND  -> GND
 *   FDC1004 SDA  -> A4
 *   FDC1004 SCL  -> A5
 *   FDC1004 CIN1 -> sensor terminal 2   (sensor terminal 1 -> GND)
 *
 * Serial commands (115200 baud):
 *   z  zero / tare: use the current reading as the baseline (manual step D2a)
 *   r  reset the baseline to 0 (stream raw picofarads again)
 *
 * Each CSV row carries the current (tared) reading and a running average of the
 * last AVG_WINDOW samples to smooth out noise during calibration.
 *
 * On-device level math is intentionally omitted; the manual performs the
 * linear calibration and static-characteristic analysis in Excel.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Protocentral_FDC1004.h>

// Sensor is wired to CIN1 in the manual's connection table.
static const fdc1004_channel_t SENSOR_CHANNEL = FDC1004_CHANNEL_1;

// Stream one sample roughly every 250 ms.
static const unsigned long SAMPLE_INTERVAL_MS = 250;

FDC1004 capSensor(FDC1004_RATE_100HZ);

// Tare offset in pF, subtracted from each reading. 0 = raw output.
static float baselinePf = 0.0f;

// Holds the most recent valid raw reading, used by the 'z' tare command.
static float lastRawPf = NAN;

// Ring buffer of the last AVG_WINDOW (tared) readings for the running average.
static const uint8_t AVG_WINDOW = 20;
static float avgBuf[AVG_WINDOW];
static uint8_t avgCount = 0;   // valid samples so far (caps at AVG_WINDOW)
static uint8_t avgHead = 0;    // next write position

// Push a value into the ring buffer and return the average of its contents.
static float pushRunningAverage(float value) {
    avgBuf[avgHead] = value;
    avgHead = (avgHead + 1) % AVG_WINDOW;
    if (avgCount < AVG_WINDOW) {
        avgCount++;
    }

    float sum = 0.0f;
    for (uint8_t i = 0; i < avgCount; i++) {
        sum += avgBuf[i];
    }
    return sum / avgCount;
}

// Discard the running-average history (e.g. after a tare/reset).
static void resetRunningAverage() {
    avgCount = 0;
    avgHead = 0;
}

static void haltWithError(const char *msg) {
    Serial.print(F("# ERROR: "));
    Serial.println(msg);
    Serial.println(F("# Check wiring and reset the board."));
    while (true) {
        delay(1000);
    }
}

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!capSensor.begin()) {
        haltWithError("FDC1004 init failed");
    }
    if (!capSensor.isConnected()) {
        haltWithError("FDC1004 not responding on I2C");
    }

    Serial.println(F("# FDC1004 capacitive level sensor"));
    Serial.println(F("# commands: z=tare/zero, r=reset baseline"));
    // CSV header for Excel import.
    Serial.println(F("time_ms,capacitance_pf,avg20_pf"));
}

static void handleSerialCommand() {
    while (Serial.available() > 0) {
        char c = Serial.read();
        switch (c) {
            case 'z':
            case 'Z':
                if (!isnan(lastRawPf)) {
                    baselinePf = lastRawPf;
                    resetRunningAverage();
                    Serial.print(F("# tared: baseline = "));
                    Serial.print(baselinePf, 4);
                    Serial.println(F(" pF"));
                } else {
                    Serial.println(F("# tare ignored: no valid reading yet"));
                }
                break;
            case 'r':
            case 'R':
                baselinePf = 0.0f;
                resetRunningAverage();
                Serial.println(F("# baseline reset to 0 pF (raw output)"));
                break;
            default:
                // Ignore whitespace / unknown characters silently.
                break;
        }
    }
}

void loop() {
    static unsigned long lastSample = 0;

    handleSerialCommand();

    if (millis() - lastSample < SAMPLE_INTERVAL_MS) {
        return;
    }
    lastSample = millis();

    fdc1004_capacitance_t m = capSensor.getCapacitanceMeasurement(SENSOR_CHANNEL);

    if (isnan(m.capacitance_pf)) {
        Serial.print(millis());
        Serial.println(F(",NaN,NaN"));
        return;
    }

    lastRawPf = m.capacitance_pf;

    float tared = m.capacitance_pf - baselinePf;
    float avg = pushRunningAverage(tared);

    Serial.print(millis());
    Serial.print(',');
    Serial.print(tared, 4);
    Serial.print(',');
    Serial.println(avg, 4);
}
```

---

## Appendix B — Raw Data

All raw measurements and the calibration chart are in `docs/Measurements.xlsx`:

- **Sheet1** — baseline + three-level (empty/half/full) readings for the four
  configurations (wide/thin strips × inside/outside), with base capacitance and
  electrode separation.
- **Sheet2** — full calibration of the wide-strip / outside sensor: 11 levels,
  3 repetitions each, the capacitance-vs-level chart, and the static-characteristic
  analysis block (mean, spread, StDev, residuals, predicted height, and the
  `SLOPE`/`INTERCEPT`/`RSQ`-based metrics cited in §6).
