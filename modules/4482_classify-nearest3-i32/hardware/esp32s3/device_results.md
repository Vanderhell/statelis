# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the isolated scalar classifier implementation.
- Compile succeeded: 278,651 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three repeats covered 37,206 calls: all 2,401 quadruples from the Cartesian product of seven int32 endpoint/near-zero values, 30,000 seeded full-width sample/center triples, and null-output rejection.
- Independent Python arbitrary-precision distance comparison matched every class index; ties resolved to the lowest center index. Null output preserved the sentinel.
- Mean observed cost was 95.769 cycles (~0.399 us at 240 MHz); maximum observed was 3,769 cycles, an interrupt/measurement outlier. This is not a WCET bound.
