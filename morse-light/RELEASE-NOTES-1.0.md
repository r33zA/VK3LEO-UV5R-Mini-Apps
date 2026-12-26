# MORSE LIGHT 1.0 — Draft release notes

> [!WARNING]
> **Application updates and data retention**
>
> Updating or reinstalling MORSE LIGHT may erase existing saved messages and settings due to a limitation in the upstream Open-UV5R-Mini firmware.
>
> This behaviour has been confirmed on firmware 1.0.26. Saved messages and settings survive normal radio power cycles.
>
> A feature request has been submitted to the firmware developer to preserve application data during updates. A fix has not yet been confirmed.
>
> **Before updating, manually record any important saved messages and settings.**

Status: **Final v1.0 build validated.** All planned functional release tests passed. Integration into main and public release publication remain pending.

MORSE LIGHT is an optical Morse signalling utility for Open-UV5R-Mini. It uses the radio's built-in flashlight, not an RF transmission.

## Features

- Nine quick messages, including the SOS distress prosign and G'DAY MATE.
- Custom messages up to 40 characters with a two-line multi-tap editor and confirmed clear-all.
- Five persistent 40-character personal message slots; send, edit, save, overwrite or delete.
- Six speeds from 5 to 20 WPM.
- Once, 2, 3, 5 or continuous repeats, with 3, 5 or 10-second dark gaps.
- Live character/element progress, finite repeat count and countdown.
- Explicit start confirmation, MENU/EXIT stop and precautionary interruption handling.
- Persistent settings, save/delete feedback and context-sensitive keypad hints.

## Compatibility and testing

Target: Open-UV5R-Mini 1.0.26 or later with required documented features.

Validated hardware: UV-5R Mini NRFB V0.05 / HW V1.7.
Tested firmware: 1.0.26.

- v0.8 hardware checks: 16/16 passed.
- Initial v1.0 hardware smoke test: 10/10 passed.
- Final v1.0 refinement checks: 10/10 passed.
- Final strict host regression suite: passed.
- Final validated application build: `3cd6d4f`.
- Final application transfer size: **11,672 bytes**.

Other hardware variants have not been independently verified.
Actual optical pulse durations and RAM/stack usage remain unmeasured.

## Final interface refinements

- Save Settings remains on the Settings screen.
- Save confirmation and unchanged-settings feedback appear in Settings.
- Removed the development preview label from About.
- Shortened the manifest warning to comply with the upstream limit.
- Expanded documentation to include 14 actual screenshots.
- No changes to the Morse timing engine or persistent record format.

## Important limitations

Updating to v0.8 and subsequently from v0.8 to v1.0 erased stored messages and settings on the tested firmware, although both survive normal power cycles. Copy important data before updating or deleting the app. A request for firmware-side preservation has been submitted by the maintainer; no fix is assumed. No direct flash workaround is used.

SOS is for genuine distress only. Never aim the torch at eyes or drivers. Optical signalling is supplementary to emergency services. Ordinary physical PTT behaviour is not changed by the app.

## Release checklist

- [x] v0.8 functional validation and size record
- [x] Draft user guide and release notes
- [x] Upstream storage preservation request submitted (maintainer reported)
- [x] Square PNG application artwork and manifest integration
- [x] Fourteen actual screenshots and documentation integration
- [x] Final v1.0 About screenshot
- [x] Production version, manifest warning and About screen
- [x] Final v1.0 strict host test
- [x] Final v1.0 target smoke test and transfer size
- [ ] Integrate MORSE LIGHT into main, preserving the separate VK HAM REF development branch
- [ ] Publish versioned GitHub release and stable installation instructions

Physical optical timing measurement is intentionally deferred and not claimed as completed. Do not publish until final build and smoke tests pass.
