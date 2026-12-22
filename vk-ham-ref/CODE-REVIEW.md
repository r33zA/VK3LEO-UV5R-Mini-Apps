# VK HAM REF — code and memory review

Date: 22 December 2026. Reviewed v0.8 source, manifest and existing C host regression suite at `da37570f92bf6f099492572665f29ce357535baf`. Review is static plus the previously reported passing host suite and hardware checks, not a new compiled target measurement.

## Code review

| Area | Finding |
| --- | --- |
| Allocation | No malloc/free, recursion, large dynamic buffers or persistent app storage. Reference data declared static const. |
| Rendering | tick() redraws on full or dirty only. Screen rows and directory columns bounded for existing strings. All 830 reference strings checked programmatically, zero over 20 characters. |
| Navigation | Selection clamping, page scrolling, region offsets and two-digit airport entry reviewed. All 60 airport profiles and region counts consistent. Current dispatch keeps current_ref() on actual leaf pages. |
| Formatting | Integer-only CB and marine formatting, no floating point or printf in firmware source. Existing CB and marine buffers fit their current formats. |
| RF safety | No tune, TX, settings-write or channel-write calls in the application. Normal firmware behavior is outside app control. |
| Runtime work | No blocking waits or unbounded user-input loops; marine channel lookup scans at most 74 rows. Actual display timing has not been measured. |
| Test baseline | User's macOS strict C11 host test passed. A host stub cannot establish target ABI or memory layout. |

No critical defect identified in this review. Recommended defensive improvements, without feature changes:

1. Add compile-time array-count assertions and a test for contiguous region ranges and matching airport labels (existing tests already check much of this). Check every reference string and static header length as data changes.
2. Consider centralizing leaf-state guards and resetting both top and ref_sel when closing the CB guide with MENU. These are defensive cleanup; no current reproducible crash found.
3. Avoid formatting the CB usage text twice per rendered row if changing that formatter anyway. Benefit is small; prefer keeping tested formatting unless measurement shows a need.
4. Keep source version, About display and manifest in sync, and update the manifest's stale hardware-validation warning at v0.9.
5. Extend tests with mixed-key sequences, repeated entry/exit, partial entry cancellation and invalid numeric input for CB/marine, plus AddressSanitizer and UndefinedBehaviorSanitizer on a supported host.

## Memory accounting

Source inspection counts (not linker output):

| Item | Count / estimate |
| --- | ---: |
| Source file | 56,662 bytes |
| Reference string arrays | 84 |
| Reference string entries | 830 |
| Reference string occurrences including NUL | 13,508 bytes |
| All source string literal occurrences including NUL | 18,259 bytes |
| Distinct source string literals including NUL | 13,415 bytes |
| String reference pointers, assuming 32-bit pointers | 3,320 bytes |
| Page records (91 x 16 bytes assumed) | 1,456 bytes |
| Region records (8 x 20 bytes assumed) | 160 bytes |
| Marine-use records (21 x 12 bytes assumed) | 252 bytes |
| Marine channel records (74 x 20 bytes assumed) | 1,480 bytes |
| Mutable file-scope state (20 int + 5 bool, nominal before alignment) | 85 bytes |

These estimates assume 4-byte int/pointers/enum and 1-byte bool; compiler alignment, literal merging, inlined strings, embedded identifiers, linker placement, metadata and instructions change the actual image. Summing the estimated constant table structures and pointer arrays gives 6,668 bytes. Adding distinct source literals gives a rough data-accounting scale of about 20 KB before instructions; this is neither a precise section size nor an upper/lower bound. Do not compare the 56 KB C text file directly with the app slot capacity.

The [upstream app development guide](https://megathelegend.github.io/Open-UV5R-Mini/wiki/make-apps.html) documents 1,536 bytes for shared app variables and 16 KB or 48 KB app images depending on the system/run slot. Nominal mutable state is about 5.5% of the 1,536-byte variable allocation, before alignment or compiler-generated data. The 48 KB big slot is documented in the [firmware update guide](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/PATCH-UPDATE.md). The current app is already user-reported working on hardware, but exact target image length, static RAM placement, peak stack and firmware layout compatibility remain unmeasured. No aggressive string compression, packed structs or integer-width changes justified until measurements indicate a need.

## Verification for release

- On the same known-good hardware and firmware, record app image size reported by the official builder or installed-app card, exact firmware version and relevant slot limit. If the builder offers map/section output, record it too.
- Re-run the ordinary host suite on the final candidate; optional additional host run from the repository root:

```sh
bin=$(mktemp)
cc -std=c11 -Wall -Wextra -Werror -pedantic -g -O1 \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  -Itests tests/host_test.c -o "$bin" && "$bin"
rm -f "$bin"
```

- Repeat hardware checklist after v0.9 changes; include rapid scrolling, repeated open/close, all direct-entry edge cases and receiver behavior. If needed, profile display update latency on hardware.

Local clone attempt for independent compilation failed because GitHub DNS resolution was unavailable in the execution environment. The earlier user's successful run is retained as baseline evidence, not represented as a fresh run. No firmware code or version changed by this review.

## v0.10 measured transfer size — 22 December 2026

On 22 December 2026, the maintainer supplied a v0.10 Web Apps Manager completion screenshot reading "Done. The radio restarts." and "Sending VK HAM REF: 33032 bytes". This establishes a successful reported transfer of 33,032 bytes (32.26 KiB), consistent with the earlier rounded +32K indicator. Compared with the documented 48 KiB big-slot capacity (49,152 bytes), that transfer length represents 67.20%, leaving a nominal difference of 16,120 bytes (15.74 KiB). This is a transfer-size measurement, not a linker section breakdown or an independent measurement of raw executable size, RAM, peak stack, flash allocation overhead or all available radio storage. The exact firmware/layout identification and wider hardware compatibility remain to be confirmed. The screenshot is not evidence of the remaining focused UI checks.

No aggressive compression or table packing recommended on this evidence alone. See the [release tracker](RELEASE-REVIEW.md) for current validation status.
