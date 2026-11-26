# ESP32-S3 device test: rm_sensor_vote_weighted_i32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- Build and flash: PASS; image 311,204 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- Whole-sketch measurements include framework and test harness; voter has no retained state.

## Test results

- Six fixed checks: grouped-category strict majority, `UINT32_MAX` weights, zero total, exact split with unchanged output, null output, and dominant winner among maximum weights.
- 8,000 exhaustive small-domain value/weight tuples.
- 117,649 edge-grid tuples from representative int32 values and uint32 weights, including zero, adjacent maxima, and full maxima.
- 1,000,000 seeded full-width cases matched an independent array/count aggregation oracle and were checked against three cyclic input permutations.
- Serial result: `RMDEVICE|rm_sensor_vote_weighted_i32|PASS|known=6|exhaustive=8000|edge=117649|random=1000000|cycles_x100=10205|min_x100=10204|max_x100=10206|cpu_mhz=240|out=0|sink=0`

## Timing

Ten 100,000-vote batches measured 102.04–102.06 cycles per call (about 425 ns at 240 MHz), including loop and input generation.

## Purpose and category

Three-channel categorical voter returns a code only when its combined uint32 confidence weight strictly exceeds half the total. Category: confidence-weighted redundant sensor voting / diagnostics. It rejects ties and weak pluralities. Use calibrated independent confidence scores; it does not handle continuous measurements, missing channels, or health exclusion.
