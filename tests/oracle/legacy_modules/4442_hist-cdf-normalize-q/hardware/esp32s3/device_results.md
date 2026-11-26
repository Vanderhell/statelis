# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware included the production normalization and scalar packet-loss-rate sources.
- Compile succeeded: 278,823 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three deterministic runs each covered 516 CDF arrays: 16 explicit boundary/invalid cases and 500 seeded arrays. Total: 1,548 calls and 47,379 CDF entries.
- Independent Python Fraction plus ties-to-even oracle matched status and all output entries. Cases include Q0/Q31, ties, UINT32_MAX denominator, sorted valid arrays, decreasing CDF rejection, zero total, empty input, null pointers, invalid scale, and exact in-place operation. Invalid calls preserved output or aliased input contents.
- Mean cost was 4,755.759 cycles (~19.82 us at 240 MHz); maximum observed was 22,468 cycles. Cost includes monotonicity validation and all scalar integer divisions. It is an observed mean/max, not a WCET bound.
