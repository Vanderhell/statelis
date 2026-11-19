# ESP32-S3 device test: rm_accumulate_minmax_i32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- Build and flash: PASS; whole image 310,544 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- The state is 12 bytes on this target ABI; whole-image totals include the runtime and harness.

## Test results

- Six fixed checks: first sample, `INT32_MIN`, `INT32_MAX`, repeated extremes, malformed min/max state rejected unchanged, null pointer.
- Exhaustive 65,536 ordered int8 sample pairs from fresh state.
- 1,000,000 seeded full-width samples checked at every prefix against an independent min/max model.
- 1,000,000 alternating samples in [-99,999,99,999] checked as a separate long run.
- Serial result: `RMDEVICE|rm_accumulate_minmax_i32|PASS|known=6|exhaustive=65536|random=1000000|longrun=1000000|cycles_x100=5532|min_x100=5532|max_x100=5533|cpu_mhz=240|min=-99998|max=99999|sink=0`

## Timing

Ten 100,000-call batches measured 55.32–55.33 cycles per sample (about 231 ns at 240 MHz), including loop and deterministic sample generation.

## Purpose and category

Track both exact extrema since state initialization. Category: sensor diagnostics and calibration range tracking. Useful when a firmware task needs both minimum and maximum observed values. A single-extremum tracker is smaller if only one is needed; reset boundaries and concurrency are caller responsibilities.
