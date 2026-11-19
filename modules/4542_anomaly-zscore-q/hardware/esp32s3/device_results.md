# ESP32-S3 device result: rm_anomaly_zscore_q

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Compiled and flashed successfully. Three deterministic passes ran 30,818 vectors each (92,454 total). The vectors exhaust value and mean in -8..8, positive standard deviations 1..8 and Q widths 0..8; include int32 extremes, maximum difference, denominator edges, invalid denominator/Q and output-overflow cases; and include 10,000 seeded full-width vectors per pass. All status/output pairs matched an independent Python `fractions.Fraction` nearest-even oracle, including unchanged sentinel on rejected calls. Mean 317.941 cycles/call; observed maximum 4,754 cycles at 240 MHz, not a WCET guarantee.

Build: 278,699 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce via `python verify_device.py COM36`.

## Use

Computes a signed fixed-point standardized residual from caller-provided value, mean and positive standard deviation. Useful for deterministic sensor/ADC anomaly diagnostics when the application already owns calibrated statistics and threshold policy. It belongs to fixed-point diagnostics/anomaly scoring. It does not estimate a distribution or define an anomaly threshold; large scaled scores can fail rather than saturate. Consider hardware floating point or a narrower checked subtraction/Q-division composition when that better matches target and domain.
