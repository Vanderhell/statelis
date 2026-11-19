# ESP32-S3 results: `rm_remove_mean_i32`

## Device

- ESP32-S3, esptool-confirmed MAC `3c:0f:02:d9:76:f0` on COM36, 240 MHz, USB Serial/JTAG.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10 build and upload PASS.
- Firmware image 280,475 bytes flash (21% of 1,310,720); globals 22,252 bytes (6% of 327,680), including static input/output working buffers, runtime and test transport.

## Test and independent oracle

Three reset sessions sent 10,000 blocks each, lengths 1..32, totaling 30,000 blocks and 495,394 samples. Inputs include singleton signed limits, mixed signed extrema, repeated extrema, ties/cancellation, and deterministic seeded full-width int32 samples. For each block the device returned the nearest-even mean, every exact int64 centered sample, and cycle count. Python `Fraction` independently computed `round(Fraction(sum(samples), count))` and each deviation. All outputs matched; framing and transfer checks passed.

| Run | Blocks | Samples | Mean cycles/block | Max observed |
|---:|---:|---:|---:|---:|
| 1 | 10,000 | 165,624 | 639.85 | 4,298 |
| 2 | 10,000 | 164,508 | 635.22 | 4,389 |
| 3 | 10,000 | 165,262 | 638.73 | 4,314 |
| Total | 30,000 | 495,394 | 637.93 | 4,389 |

At 240 MHz the measured mean is 2.66 microseconds per block for the average 16.5-sample block. Per-block cost changes with length, and maximum readings include interrupts; these measurements are not a hard worst-case execution bound.

## Host, compiler and footprint evidence

GCC strict C test passed 100,785 small exhaustive, edge and seeded arrays plus invalid arguments. Python exact Fraction differential passed 100,004 full-width arrays. Clang strict syntax, clang-cl `/W4 /WX`, and Xtensa build passed. Full cross-compiler test executables were not built. ASan/UBSan unavailable because MinGW lacks `libasan` and `libubsan`.

Host GCC `-O2`: 100,000 blocks x 256 samples in 26 ms (one run). GCC `-Os` object text: 244 bytes. Caller memory dominates this helper: int32 input plus int64 output arrays.

## Embedded fit

Useful for bounded ADC/audio block DC removal where retaining the block and allocating int64 output is acceptable. It is a poor fit for streaming one sample at a time, tight-RAM MCUs, or systems where a running IIR/DC blocker suffices. On FPU targets a floating block mean may be simpler; on no-FPU targets, int64 division cost and doubled buffer still need consideration.
