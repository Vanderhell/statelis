# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated scalar classifier implementation.
- Compile succeeded: 278,583 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats covered 31,032 calls: all 343 triples from the Cartesian product of seven int32 endpoint/near-zero values, 30,000 seeded full-width triples, and null-output rejection.
- Independent Python arbitrary-precision absolute-distance comparison matched every class index; exact ties selected class 0. Null output preserved the sentinel.
- Mean observed cost was 73.520 cycles (~0.306 us at 240 MHz); maximum observed was 4,477 cycles, an interrupt/measurement outlier. This is not a WCET bound.
