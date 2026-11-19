# ESP32-S3 result: `rm_predict_median3_i32`

## Disposition and category

**SPECIALIZED; isolated.** Category: stateless one-step predictor for three caller-supplied prior signed samples; returns the median under signed int32 ordering.

## Board and correctness evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware flashed to COM36 and flash hash verified.
- Firmware exhaustively checked all 16,777,216 int8 triples. For each output, an independent property required both that the result is one of the inputs and that it lies between the minimum and maximum; these conditions uniquely identify the median of three values. Zero failures.
- An additional 100,343 directed-extreme and seeded full-width int32 triples were compared with Python `sorted()` and matched exactly.
- Existing strict GCC C99 host test passed the exhaustive int8 domain and boundary vectors. Strict Xtensa GCC `-Wconversion -Werror`, Clang, and clang-cl source compiles passed. ASan/UBSan runtimes are unavailable in the installed MinGW toolchain.
- Stateless per sample; long-run accumulated-state testing does not apply.

## Measured cost

- Target timing: 69 cycles/call, about 0.288 microseconds at 240 MHz. Includes loop and volatile-input overhead.
- Xtensa GCC 14.2.0 at `-Os`: 20 B `.text`, zero `.data`/`.bss`, 32 B reported static stack.
- Complete Arduino test image: 310,108 B flash, 22,184 B globals; startup free heap 352,636 B. These figures include runtime and serial harness.
- Host GCC `-O2`, five million calls: compare/swap 0.009 s; min/max formula 0.010 s. Both reset and produced the same volatile sink checksum, 68,943,872. Host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** firmware already holds three prior telemetry samples and needs a robust next-value estimate before residual coding; the median suppresses a single extreme prior sample and cannot overflow.

**Not useful when:** no residual codec or prediction consumer exists, last-value prediction is adequate, samples are uncorrelated, or a richer signal model is needed. This routine alone does not compress data or guarantee storage savings.

## Redundancy analysis and rationale

The production `rm_running_median3_i32` is a stateful rolling filter that includes the current sample and has startup behavior; it is not this stateless predictor over the three previous samples. No matching public stateless predictor was found. Keep SPECIALIZED and isolated because the contract is exact and compact, while its benefit depends on the caller's prediction/residual workload.
