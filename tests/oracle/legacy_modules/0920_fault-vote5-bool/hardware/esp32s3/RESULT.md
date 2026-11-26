# ESP32-S3 result: `rm_fault_vote5_bool`

## Disposition and category

**SPECIALIZED; isolated.** Category: stateless equal-weight majority decision for five Boolean fault/status channels. Return true when at least three inputs are true.

## Board and correctness evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and the flash hash verified.
- All 32 five-input Boolean tuples were sent to the board and matched an independent Python true-count oracle. Firmware also repeated all 32 tuples 10,000 times (320,000 exact checks); zero mismatches or startup failures.
- The existing strict GCC host test passed the same exhaustive 32-case domain. Strict Xtensa GCC, Clang, and clang-cl C11 builds passed.
- Sanitizers were not run. The finite input domain was exhaustively covered, and the unsigned count is bounded from zero through five. Stateless; accumulated long-run testing does not apply.

## Measured target cost

- Direct function: 72 cycles/call, about 0.30 microseconds at 240 MHz. The 10,000-call timing loop includes loop overhead and volatile input stores/loads.
- Generic comparison: pack the five booleans into bits and call existing `rm_bitset_count_ones_u32`, then compare the count with three. This measured 95 cycles/call in the same firmware and harness form.
- Xtensa GCC 14.2.0 at `-Os`: direct function 33 B `.text`, zero `.data`/`.bss`, 32 B reported static stack. The generic population-count function used 55 B `.text` plus 12 B literal; the Boolean packing/threshold adapter used another 51 B `.text`, 118 B combined without LTO.
- Complete comparison firmware used 310,304 B flash and 22,184 B globals; startup free heap was 352,636 B.

## Embedded usefulness

**Useful when:** a safety/status path has exactly five equal-priority Boolean channels and needs a compact majority decision without packing bits or invoking a general population count. The fixed odd count has no tie case.

**Not useful when:** inputs have unequal weights, some channels may be missing/invalid, the quorum is configurable, or a set of bits is already available. For a bitset, use the existing population-count primitive and choose a threshold explicitly.

## Redundancy analysis and rationale

No existing five-input Boolean majority API was found. `rm_bitset_count_ones_u32` can compose the same decision, but on this target the direct primitive used 33 B `.text` and 72 cycles versus 118 B across the population-count function and adapter and 95 cycles. The fixed contract earns a narrow SPECIALIZED disposition through measurable flash and runtime savings. There is no production API integration.
