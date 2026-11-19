# ESP32-S3 device result: rm_cluster_update_center_i32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Firmware compiled and uploaded successfully. Three deterministic passes ran 28,565 cases each (85,695 total): every prefix update for every sample sequence of lengths 1 through 5 over {-2,-1,0,1,2}; directed positive/negative ties-to-even, int32 and int64 endpoints, zero/count-overflow and addition-overflow states; plus 10,000 seeded full-width samples and admissible sum/count states per pass. All outputs and failure atomicity matched an independent Python integer oracle that calculates the exact rational mean and rounds ties to even. The firmware reports 370.710 mean call cycles and 4,657 maximum call cycles at 240 MHz. The maximum is an observed maximum, not a WCET guarantee.

Build size: 278,923 bytes flash (21% of configured 1,310,720-byte application limit); 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Device transport/verification: `verify_device.py COM36`.

## What it does and use

Maintains an exact caller-owned signed 64-bit sum and unsigned 32-bit sample count, then returns the current nearest-even integer mean. Useful for online scalar cluster calibration or telemetry where history cannot be retained and checked update semantics are desirable. It belongs to the specialized online statistics / clustering category.

For a production streaming system, connect each successful output state to the next update; this device run tests the helper as a stateless API over a broad deterministic set of valid states and exhaustive short-sequence prefixes, not an uninterrupted 100k-step on-device chain. The existing host long-run experiment covers one million actual sequential updates. The checked helper?s 64-bit division cost should be evaluated on each target before adoption.
