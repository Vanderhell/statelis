# ESP32-S3 device results

- Target: ESP32-S3 v0.2 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG on COM36. Firmware used the production `rm_hist_contrast_stretch_u8` source.
- Compile succeeded: 278,639 bytes flash and 21,436 bytes globals. Upload completed with flash hash verification.
- Three deterministic runs each executed 308 histograms and generated 78,848 LUT entries. Total: 924 calls and 236,544 compared LUT entries.
- An independent Python integer quotient/remainder nearest-even oracle matched every status and LUT byte. Coverage includes all-zero failure, one-level identity, low/high endpoint bins, sparse/dense patterns, extreme bin counts, null pointers, and 900 seeded distributions. Every successful LUT was checked for monotonicity and endpoint mapping.
- Mean observed cost was 5,396.397 cycles (~22.485 us at 240 MHz); maximum observed was 8,078 cycles. This is not a WCET bound.
