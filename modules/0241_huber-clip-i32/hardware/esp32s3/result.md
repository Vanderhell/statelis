# ESP32-S3 device test: rm_huber_clip_i32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- Build and flash: PASS; image 310,480 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- Whole-sketch figures include the runtime and harness.

## Test results

- Seven fixed cases: threshold zero, `INT32_MIN`, adjacent/full negative endpoint, `INT32_MAX`, threshold `2^31`, `UINT32_MAX`, and null output with unchanged sentinel.
- Exhaustive 263,425 pairs for residuals [-512,512] and thresholds [0,256]. Checked exact clamp result and idempotence.
- 1,000,000 seeded full-width residual/threshold pairs compared to independent int64 clamp model.
- Serial result: `RMDEVICE|rm_huber_clip_i32|PASS|known=7|exhaustive=263425|random=1000000|cycles_x100=8491|min_x100=8490|max_x100=8491|cpu_mhz=240|out=-9973|sink=1411`

## Timing

Ten batches of 100,000 calls measured 84.90–84.91 cycles per call (about 354 ns at 240 MHz), including loop and input generation. An inline clamp can remove function-call overhead.

## Purpose and category

Inclusive symmetric residual clamp to `[-threshold,+threshold]` with safe full-width threshold handling. Category: robust estimation / sensor fusion and control. It provides the Huber influence clipping map only; it does not compute Huber loss/weights or calibrate the threshold.
