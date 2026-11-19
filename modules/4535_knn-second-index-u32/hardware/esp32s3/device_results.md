# ESP32-S3 device result: rm_knn_second_index_u32

Date: 2026-11-06. Target: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Firmware compiled and uploaded. Three deterministic passes ran 31,845 cases each (95,535 total). Coverage includes exhaustive arrays of lengths 2..7 over values 0..3, invalid lengths, equal minima, UINT32_MAX/zero/midpoint boundaries, and 10,000 seeded full-width arrays of length 2..64 per pass. Every result matched the independent Python full-sort oracle ordered by `(distance,index)`, including invalid-output preservation. Mean 273.484 cycles/call; observed maximum 5,751 cycles at 240 MHz, not a WCET guarantee.

Build: 278,551 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce host control with `python verify_device.py COM36` from this directory.

## Use

Returns the stable second-smallest index from precomputed unsigned costs using one O(n) scan and constant state. Useful for a KNN runner-up, ambiguity margin, or deterministic fallback selector in embedded telemetry/sensor matching. It belongs to bounded selection / nearest-neighbor support. It is unnecessary if only the minimum is needed or input is sorted; top-k needs a broader selection structure.
