# MORSE LIGHT 0.2

Development preview for Open-UV5R-Mini. Original MIT implementation. Uses the documented flashlight feature only; no RF calls, storage writes, or firmware modifications. It does not disable ordinary physical PTT behavior of the radio.

## Controls

- Main menu: UP/DOWN and MENU, or 1 for Quick Send and 2 for About.
- Quick Send: UP/DOWN and MENU, or 1–9, to review a preset. This does not start signalling.
- Confirmation: MENU sends once; EXIT cancels.
- Sending: MENU or EXIT stops immediately on the delivered key event. The app switches the torch off on leave; a full redraw while active aborts as a precaution.
- Result: MENU returns to confirmation; EXIT to presets.

Presets: SOS, NEED HELP, I AM OK, WAIT HERE, YES, NO, THANK YOU, TEST, G'DAY MATE. SOS is the single nine-element distress group, not three spaced letters. Do not send distress signals as a casual test; use TEST in a controlled environment and never aim the torch at drivers or eyes. Optical signalling is supplementary, not a substitute for contacting emergency services.

Nominal timing at 8 WPM: 150 ms dot, 450 ms dash; 150/450/1050 ms element/letter/word gaps. Timing uses the International Morse ratios in [ITU-R M.1677-1](https://www.itu.int/rec/R-REC-M.1677-1-200910-I/en). Cooperative firmware ticks and display work may lengthen intervals; actual light timing is unmeasured. No background mode, no automatic repeat, no automatic SOS at launch.

## Install and test

Follow the [repository installation instructions](../README.md#install-apps). In **Apps from other people**, add `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/morse-light-dev` once, then choose **Install** on the MORSE LIGHT card. To check for updates, reconnect the radio and click **Sync**, then **Update** if offered. Use a known-good backup and the same radio/firmware used for VK HAM REF. Do not install on compiler error. If the Light API is absent, sending is unavailable. No firmware upgrade is implied.

Host tests from the repository root: `sh tests/morse-light/run.sh`. The test double checks all nine presets against independently written waveform strings, letters/digits, rollover, cancellation, missing/short API tables and display bounds. This is not hardware or firmware ABI verification.

## Roadmap

0.1 quick messages and timing engine; 0.2 ninth preset (G'DAY MATE), with all nine entries visible; 0.3 native custom text entry; 0.4 persistent personal messages; 0.5 speed/repeat/progress refinements; 0.6 polish and tests. Five 40-character saved messages are planned, not implemented. Storage API compatibility must be verified before promising persistence.

## Attribution

Original software MIT, see root LICENSE. Uses the documented [Open-UV5R-Mini app API](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/MAKE-APPS.md). Concept inspired by optical Morse utilities including Rostislav Persion's TORCH MORSE; no source copied or bundled. Morse signal mappings and timing ratios are technical facts.
