# Reduced mediant of two signed rational values

## What it does and category

`rm_fraction_mediant_i32` first canonicalizes two numerator/denominator pairs, computes `(a_num + b_num) / (a_den + b_den)`, then reduces the result. It rejects zero denominators, invalid or aliased outputs, and results that do not fit. Category: exact rational arithmetic and interval refinement.

For positive denominators, the mediant lies between the two input fractions and is useful in Farey sequences, rational search, and exact subdivision of an interval. It is not the arithmetic mean; general averaging should use rational addition and division or a dedicated average contract.

## ESP32-S3 validation

- Hardware: ESP32-S3 revision v0.2, native USB Serial/JTAG, 240 MHz, 8 MB embedded PSRAM.
- Toolchain: Arduino ESP32 core 3.3.10, esptool 5.3.0, Xtensa GCC 14.2.0, `-Os`.
- Complete test sketch: 311,480 bytes flash (of 1,310,720) and 22,192 bytes global RAM (of 327,680), including runtime and oracle harness.
- Upload and flash hash verification succeeded.
- Boundaries passed for `1/3` and `1/2` producing `2/5`, negative denominator normalization, zero fractions, zero denominator, unrepresentable denominator, `INT32_MIN` endpoint arithmetic, aliased outputs and null output.
- Stability run: 1,000,000 deterministic full-width signed numerator/denominator pairs (zero denominators replaced by `INT32_MIN`), checked against an independent exact `int64_t` canonicalization and mediant reference. All matched. Checksum: `-1787835665`.
- Timing: 25 × 10,000 calls at 240 MHz for the `1/3`, `1/2` mediant. Mean 12,690.02 cycles/call (about 52.88 μs); observed range 12,689.0–12,690.5 cycles/call. Includes input reduction, output reduction, GCD/division, loop and checksum overhead.
- Serial result: `RMDEVICE|rm_fraction_mediant_i32|PASS|stress=1000000|checksum=-1787835665|stress_cycles=2694218017|batch=10000|min_cycles_x100=126890|mean_cycles_x100=1269002|max_cycles_x100=126905|cpu_mhz=240`.

Timing is specific to this compiler and target.
