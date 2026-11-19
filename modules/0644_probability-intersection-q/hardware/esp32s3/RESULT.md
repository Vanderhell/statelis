# ESP32-S3 validation: rm_probability_intersection_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Computes the Q16.16 probability of the intersection of two independent events: `p*q/65536`, rounded to nearest with ties to even. Both inputs include the exact endpoints 0 and 65536. Category: fixed-point probability arithmetic. The operation is stateless, constant-time, heap-free, and leaves output unchanged for null or out-of-range inputs. The probability interpretation requires independence.

## Device validation

- Exhaustively checked all 65,536 pairs with raw inputs 0..255 against an independent complement identity: `P(A∩B)=1-P(Aᶜ∪Bᶜ)`. The reference evaluates the complementary union formula and rounds ties to even before subtraction: PASS.
- Checked 20,000 seeded full-range Q16.16 pairs against that oracle; verified commutativity, output bounds, monotonicity, and `intersection(p,65536)=p`: PASS.
- Checked ties `(1,32768)->0` and `(3,32768)->2`, zero/full-scale endpoints, `(65535,65535)`, invalid value 65537, null output, and failure-output preservation: PASS.
- Device suite elapsed: 70,607 microseconds.
- Strict host GCC C11 smoke test and candidate Python tests passed. Candidate research also records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

A 10,000-call ESP32-S3 cycle-counter sample measured 44.54 cycles per call (about 0.186 microseconds at 240 MHz). Xtensa object size was 81 bytes of text, zero data, and zero BSS. Candidate research reports an 8-byte stack frame. The full test firmware used 310,452 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; totals include the test harness and runtime. The candidate allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for Arduino. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for exact intersection probabilities in compact sensor fusion, reliability, or event filtering where the inputs are independent and a deterministic Q16.16 contract is needed. It computes one widened product and one final rounding, avoiding intermediate fixed-point rounding.

Not useful when event dependence matters, because a joint probability must replace the independence assumption. A generic fixed-point multiply may suffice if it already has the same range checks and nearest-even semantics. Use floating point when the MCU's FPU and broader numerical model make it more suitable. Probabilities outside `[0,1]` are intentionally rejected.

## Artifacts

`esp32s3.ino` contains the complement-union oracle, exhaustive low-range pairs, random full-range properties, ties, endpoints, invalid cases, and timing. `verify_device.py` checks counts and zero failures. `tests/host_smoke.c` covers ties and endpoint identity; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original disposition.
