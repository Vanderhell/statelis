# ESP32-S3 validation: `rm_interval_mean_u32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,495 bytes flash; 23,548 bytes globals (512-element U32 work array).
- Firmware runs the isolated C experiment. Python independently computes floor means using arbitrary-precision sums, then hashes every expected result for on-device comparison.

## Results

| Workload | Blocks | Mean cycles/block | Mean time/block | Maximum observed |
|---|---:|---:|---:|---:|
| Exhaustive arrays of length 1–6, entries 0–3 | 5,460 | 143.85 | 0.599 us | 1,250 cycles |
| Seeded full-U32 arrays, lengths 1–512 | 50,000 | 1,921.99 | 8.008 us | 4,783 cycles |

All 55,460 result hashes matched. The randomized workload averages roughly 256 values per block; its timing includes the full scan and integer division. Maxima are observed samples, not WCET bounds. Stateless block operation; long-run accumulation test does not apply.

## Embedded use and cost

Useful for timer diagnostics or communication timing when firmware captures an interval block and wants an exact floor mean without heap use. A local `uint64_t` sum and divide is an equally simple and faster alternative for a single call site; a rolling mean or fractional period requires another contract. On the ESP32-S3 this scan is about 8 us per 256-value block in the tested workload, and host object cost is 176 bytes text / 8-byte stack. GCC strict, independent 55,460-case host differential, Clang strict, clang-cl `/W4 /WX`, and Arduino/Xtensa validations passed. Sanitizer runtime unavailable.
