# ESP32-S3 validation: rm_probability_conditional_q

## Result

Validated on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, and Xtensa ESP GCC 14.2. The device suite reported zero failures.

## What it does and category

Computes `P(A|B)=P(A∩B)/P(B)` from Q16.16 raw `joint` and `condition` values, rounded to nearest with ties to even. The contract requires `0<=joint<=condition<=65536` and `condition>0`. Category: fixed-point probability arithmetic. The function is stateless, constant-time, heap-free, and leaves output unchanged for invalid inputs.

## Device validation

- Exhaustively checked all 32,895 valid pairs with condition 1..255 against an independent binary-search oracle. The oracle compares `raw_candidate*condition` to the exact numerator and never uses the implementation's division to obtain the quotient: PASS.
- Checked 20,000 seeded valid full-range pairs; verified the oracle result, monotonicity in `joint`, and `condition/condition = 1`: PASS.
- Checked zero and full conditional probability endpoints, `condition=1`, `condition=65536`, `joint>condition`, zero condition, out-of-range inputs, null output, and failure preservation: PASS.
- Exact halfway rounding ties are unreachable for this domain: a tie would require `2*joint*2^16=(2k+1)*condition`, but the left side has at least 17 factors of two while `condition<=2^16`, so any integer quotient after dividing by `condition` is even, never odd. Nearest-even remains the specified rounding rule.
- Device suite elapsed: 156,276 microseconds; the binary-search reference accounts for much of this work.
- Strict host GCC C11 smoke test and candidate Python tests passed. Candidate research also records GCC and Clang-cl source validation; MSVC and sanitizers were unavailable.

## Timing and footprint

A 10,000-call ESP32-S3 cycle-counter sample measured 217.36 cycles per call (about 0.91 microseconds at 240 MHz) with variable denominator 65,535. Xtensa object size was 127 bytes of text, zero data, and zero BSS. Candidate research reports an 8-byte stack frame. Full test firmware used 310,388 bytes of flash and 22,184 bytes of global RAM, leaving 305,496 bytes from the reported 327,680-byte dynamic-memory budget; totals include test harness and runtime. The function allocates no heap.

## Build and compiler validation

Built and uploaded with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; flash hashes verified. The experimental header includes C++ linkage guards for the Arduino sketch. Host strict GCC C11 smoke test passed. MSVC, the Clang-cl harness requiring Windows SDK/UCRT, ASan, and UBSan were unavailable in the research environment; no MCU sanitizer was run.

## Embedded usefulness

Useful for bounded conditional-probability updates in sensor fusion, fault estimation, or diagnostics when the joint probability and positive conditioning probability are already available in Q16.16. It validates probability ordering and returns a bounded probability.

Not useful when `condition=0`, when joint exceeds condition, or when dependencies require a different probability model. A generic fixed-point division can be composed if it offers the same validation and rounding contract. Use floating point where an FPU and wider numerical model are preferable.

## Artifacts

`esp32s3.ino` contains the binary-search oracle, exhaustive and random valid pairs, monotonicity/endpoints, invalid preservation, and timing. `verify_device.py` checks device counts and zero failures. `tests/host_smoke.c` retains endpoint examples; `roundmath/` contains the C/C++-compatible experimental header copy. See `docs/result.md` for the original disposition.
