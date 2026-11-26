# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated nearest-center implementation.
- Compile succeeded: 278,651 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats covered 41,724 calls: exhaustive sample/center tuples for counts 1..4 over values -2..2, counts 5..8 endpoint/tie cases, 30,000 seeded full-width cases, and invalid count/null-pointer cases.
- Independent Python arbitrary-precision distance oracle matched every selected original center index; ties chose the lowest index. Invalid output remained unchanged.
- Mean observed cost was 217.635 cycles (~0.907 us at 240 MHz); maximum observed was 5,186 cycles, an interrupt/measurement outlier. This is not a WCET bound.
