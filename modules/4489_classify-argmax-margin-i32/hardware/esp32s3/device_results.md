# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated argmax-margin implementation.
- Compile succeeded: 278,691 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats covered 32,367 calls: exhaustive arrays of lengths 2..4 over values -2..2, int32 endpoint/tie cases, lengths 2..8 seeded full-width arrays, and null/count/aliased-output rejection.
- Independent Python arbitrary-precision sorting oracle matched winner and exact unsigned margin. Ties at the maximum gave margin zero and selected the first winner. Invalid calls preserved the output sentinels, including the shared-address alias case.
- Mean observed cost was 163.536 cycles (~0.6814 us at 240 MHz); maximum observed was 6,131 cycles, an interrupt/measurement outlier. This is not a WCET bound.
