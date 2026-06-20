# Capacitive Level Sensor

PlatformIO firmware for the copper-tape capacitive liquid-level sensor lab
(`docs/Lab Manual.pdf`). An Arduino Uno reads a TI **FDC1004** capacitance-to-digital
converter (ProtoCentral breakout) over I2C and streams readings as CSV for
Excel-based calibration.

## Hardware

| FDC1004 | Arduino Uno |
|---------|-------------|
| VCC     | 5V          |
| GND     | GND         |
| SDA     | A4          |
| SCL     | A5          |
| CIN1    | sensor terminal 2 (terminal 1 → GND) |

The sensor is on **CIN1 → channel 1** (the firmware reads `FDC1004_CHANNEL_1`).

## Build & run

```sh
pio run                      # compile
pio run -t upload            # flash the Uno
pio device monitor -b 115200 # watch the CSV stream
```

The ProtoCentral FDC1004 library is pulled automatically via `lib_deps` in
`platformio.ini`.

## Serial output

After a `#`-prefixed banner, the firmware prints a CSV header then one row per
sample (~every 250 ms):

```
time_ms,capacitance_pf
1234,12.3456
1484,12.3501
```

Lines starting with `#` are comments (banner, command acks) — Excel ignores them
on import.

### Commands (type in the serial monitor)

- `z` — zero / tare: use the current reading as the baseline (manual step D2a,
  zero calibration with an empty tank). Subsequent rows are relative to it.
- `r` — reset the baseline to 0 (stream raw picofarads again).

## Calibration workflow (manual section D)

1. Empty tank → press `z` to zero-calibrate.
2. Fill to 10 equally spaced levels; at each, record the ruler height and the
   streamed `capacitance_pf`.
3. Repeat 3× → 3 capacitance values per level.
4. Paste the CSV into Excel, plot capacitance vs. ruler level, add a linear trend
   line + equation, then compute linearity, sensitivity, range, span, accuracy,
   precision, and resolution.

On-device level math is intentionally omitted — the analysis lives in Excel, as the
manual specifies.
