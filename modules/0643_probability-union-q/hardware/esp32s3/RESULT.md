# ESP32-S3 validation: rm_probability_union_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Computes the Q16.16 probability that at least one of two independent events occurs: `p + q - p*q/65536`, rounded to nearest with ties to even. Valid inputs include both endpoints 0 and 65536. Category: fixed-point probability arithmetic. The routine is stateless, constant-time, heap-free, and preserves output for null or out-of-range inputs. Independence is required; dependent events need joint-probability information.

## Device validation

- Exhaustively tested all 65,536 pairs with raw inputs 0..255 against the complementary-product oracle `65536 - round_even((65536-p)(65536-q)/65536)`: PASS.
- Tested 20,000 seeded full-range Q16.16 pairs against the complementary-product oracle; checked commutativity, bounds, monotonicity in `p`, and the identity `union(p,0)=p`: PASS.
- Checked ties-to-even cases `(1,32768)->32768` and `(3,32768)->32770`, zero/full-scale endpoints, `(65535,65535)`, invalid raw value 65537, and output preservation: PASS.
- Device suite elapsed: 71,502 microseconds.
- Strict host GCC C11 smoke test and candidate Python test suite passed. Candidate research also records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

A 10,000-call ESP32-S3 cycle-counter sample measured 51.54 cycles per call (about 0.215 microseconds at 240 MHz). Xtensa object size was 101 bytes of text, zero data, and zero BSS. Candidate research reports an 8-byte stack frame. Full test firmware used 310,420 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; those totals include harness/runtime. The candidate allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for combining two independent fixed-point event probabilities in compact sensor fusion, fault detection, or reliability calculations where deterministic integer rounding matters. It handles exact zero and one endpoints and avoids intermediate fixed-point double rounding.

Not useful when events are dependent, since the joint probability is required for the union. Use floating point when the MCU has an FPU and a broader probability model is needed. A precomputed result table would consume excessive space for the full 16-bit input pair domain; a wider fixed-point format needs a separately specified contract.

## Artifacts

`esp32s3.ino` contains the complementary-product oracle, exhaustive low-range pairs, random full-range/property checks, ties, endpoints, invalid cases, and timing. `verify_device.py` checks counts and zero failures. `tests/host_smoke.c` covers the rounding ties and saturation; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original research result.
