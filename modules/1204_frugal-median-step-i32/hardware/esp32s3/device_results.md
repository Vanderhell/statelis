# ESP32-S3 validation: `rm_frugal_median_i32_experiment`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,255 bytes flash; 21,500 bytes globals.
- Firmware generates deterministic streams locally; Python regenerates them and compares final state with the independent deterministic Frugal median recurrence.
- Four scenarios each ran 100,000 updates (400,000 total).

## Results

| Scenario | Estimate | Exact Type-7 median | Absolute error | Mean cycles/update | Mean time/update | Maximum update |
|---|---:|---:|---:|---:|---:|---:|
| Seeded IID values 0–10 | 6 | 5 | 1 | 32.89 | 0.137 us | 1,113 cycles |
| Increasing `0..99,999` | 99,999 | 49,999.5 | 49,999.5 | 30.14 | 0.126 us | 1,072 cycles |
| One `INT32_MIN`, then `INT32_MAX` | -2,147,383,649 | 2,147,483,647 | 4,294,867,296 | 30.10 | 0.125 us | 1,107 cycles |
| One `INT32_MAX`, then `INT32_MIN` | 2,147,383,648 | -2,147,483,648 | 4,294,867,296 | 36.34 | 0.151 us | 1,112 cycles |

All 400,000 board updates exactly matched the independent Python recurrence. Host quality testing of 20 seeded IID streams (100k each) measured mean absolute final error 1.55 and maximum 3; board dense IID error was 1. Wide-gap and monotone cases confirm that one-unit deterministic movement does not imply a useful general median approximation. These cycle values are observed, not WCET bounds.

## Embedded use and cost

Useful for tiny-state tracking of dense, slowly varying sensor values where fixed integer work and reproducibility matter more than bounded error. Not useful when samples can jump widely, stream order can be monotone/adversarial, or a median error bound is needed. State is 8 bytes; observed updates were about 0.125–0.151 us at 240 MHz. Use an exact bounded window or specified-error quantile method for accuracy-sensitive firmware. Sanitizers unavailable in the host toolchain.
