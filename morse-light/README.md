# MORSE LIGHT 1.0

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

<p align="center">
  <img src="morse-light.png" width="160" alt="MORSE LIGHT application icon">
</p>

Version 1.0 for Open-UV5R-Mini. All planned functional release tests have passed. Original MIT implementation. Uses documented flashlight and app-specific storage features; no RF calls or firmware modifications. It does not disable ordinary physical PTT behavior of the radio.

See the [user guide](USER-GUIDE.md) for everyday operation and [draft v1.0 release notes](RELEASE-NOTES-1.0.md) for release preparation.

## Screenshots

Actual application screens captured from a UV-5R Mini during v0.8 and final v1.0 hardware testing.

| Main menu | Quick Send | New Message | My Messages |
| :---: | :---: | :---: | :---: |
| <img src="images/screenshots/01-main-menu.png" width="180"> | <img src="images/screenshots/02-quick-send.png" width="180"> | <img src="images/screenshots/03-new-message.png" width="180"> | <img src="images/screenshots/04-my-messages.png" width="180"> |

| Settings | Confirm Send | Sending | Message Complete |
| :---: | :---: | :---: | :---: |
| <img src="images/screenshots/05-settings.png" width="180"> | <img src="images/screenshots/06-confirm-send.png" width="180"> | <img src="images/screenshots/07-sending.png" width="180"> | <img src="images/screenshots/08-message-complete.png" width="180"> |

### Release interface

| About | SOS confirmation | Unsaved settings |
| :---: | :---: | :---: |
| <img src="images/screenshots/09-about.png" width="180" alt="About"> | <img src="images/screenshots/10-sos-confirmation.png" width="180" alt="SOS confirmation"> | <img src="images/screenshots/11-settings-unsaved.png" width="180" alt="Unsaved settings"> |

| Settings saved | Save failed |
| :---: | :---: |
| <img src="images/screenshots/12-settings-saved.png" width="180" alt="Settings saved"> | <img src="images/screenshots/13-settings-save-failed.png" width="180" alt="Save failed"> |

### Web Apps Manager

The application card displays the upstream data retention warning.

<img src="images/screenshots/14-app-manager-warning.png" width="720" alt="Application warning">

## Controls

- Main menu: UP/DOWN and MENU, or 1 for Quick Send, 2 for New Message, 3 for My Messages, 4 for Settings and 5 for About.
- Quick Send: UP/DOWN and MENU, or 1–9, to review a preset. This does not start signalling.
- New Message: native multi-tap editor, up to 40 characters shown across two lines with a cursor (no horizontal scrolling). # switches ABC/123, * deletes, UP/DOWN changes last character. A/B opens a clear-all confirmation: MENU clears the draft, EXIT or A/B cancels. The current ABC/123 mode is retained. Held * remains the firmware keypad lock. MENU reviews; EXIT returns home retaining the draft during this app session. Empty/space-only text and unsupported punctuation are rejected, not silently skipped. Surrounding spaces are trimmed and lowercase normalised on successful review.
- Confirmation: MENU starts the reviewed message with the displayed speed and repeat settings; EXIT returns to the editor for custom messages or cancels to presets. Both lines of a 40-character message are shown. Custom or saved text exactly SOS uses the distress prosign and warning. A/B on a custom review opens the saved-slot picker (if storage is available); select a slot and confirm with MENU.
- Sending: MENU or EXIT stops immediately on the delivered key event. The app switches the torch off on leave; a full redraw while active aborts as a precaution.
- Result: MENU returns to confirmation; EXIT to presets, custom editor or saved-message actions. A completed send shows the number of completed passes.

Presets: SOS, NEED HELP, I AM OK, WAIT HERE, YES, NO, THANK YOU, TEST, G'DAY MATE. SOS is the single nine-element distress group, not three spaced letters. Do not send distress signals as a casual test; use TEST in a controlled environment and never aim the torch at drivers or eyes. Optical signalling is supplementary, not a substitute for contacting emergency services.

Default nominal timing at 8 WPM: 150 ms dot, 450 ms dash; 150/450/1050 ms element/letter/word gaps. Timing uses the International Morse ratios in [ITU-R M.1677-1](https://www.itu.int/rec/R-REC-M.1677-1-200910-I/en). Cooperative firmware ticks and display work may lengthen intervals; actual light timing is unmeasured. No background mode or automatic signalling at launch; repeats must be started explicitly at the review screen.

## Install and test

Follow the [repository installation instructions](../README.md#install-apps). In **Apps from other people**, add `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps` once after the release is integrated into main, then choose **Install** on the MORSE LIGHT card. To check for updates, reconnect the radio and click **Sync**, then **Update** if offered. Use a known-good backup and the same radio/firmware used for VK HAM REF. Do not install on compiler error. If the Light API is absent, sending is unavailable. No firmware upgrade is implied.

Host tests from the repository root: `sh tests/morse-light/run.sh`. The test double checks all nine presets against independently written waveform strings, letters/digits, rollover, cancellation, missing/short API tables and display bounds. The editor test double checks draft validation, lifecycle, length, custom waveform, exact two-line rendering at every length from 0 to 40, and navigation. The display stub checks the sending screen is not cleared between pulses. It does not verify actual firmware keypad behavior. This is not hardware or firmware ABI verification.

## Roadmap

0.1 quick messages and timing engine; 0.2 ninth preset (G'DAY MATE), with all nine entries visible; 0.3 native custom text entry; 0.4 two-line editor and stable sending screen; 0.5 confirmed clear-all shortcut; 0.6 persistent personal messages; 0.7 speed/repeat/progress refinements; 0.8 UI polish and regression audit; 1.0 initial stable release build. Five 40-character saved messages implemented in v0.6; host and focused target tests passed. Application-update erasure has been confirmed on the tested firmware; see the retention caveat below.

## Attribution

Original software MIT, see root LICENSE. Uses the documented [Open-UV5R-Mini app API](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/docs/MAKE-APPS.md). Concept inspired by optical Morse utilities including Rostislav Persion's TORCH MORSE; no source copied or bundled. Morse signal mappings and timing ratios are technical facts.

## Validation history

- v0.2 (`498e7cf`): maintainer reported passing strict C11 host suite (nine waveforms) and 13/13 hardware checks. Photos confirm the menu, confirmation, completion and About screens. Actual optical timing and size not measured.
- v0.3: native editor integration and international warning wording, removes redundant screen labels. Draft is RAM-only and resets when the app is reopened. Maintainer's strict C11 host suite passed; 18/19 hardware checks passed, with long-message rendering unconfirmed. Maintainer reported horizontal scrolling; photos show short-message send and a partially redrawn frame. No long-message confirmation photo supplied.

- v0.4: replace the native editor's scrolling display helper with two fixed 20-character rows, retain native keypad handling and show cursor until the limit. Confirmation, sending and result already split the message; now exact content is asserted in host tests. Draw the sending frame once, update only changing rows with padded text; optical timing engine unchanged. Maintainer reported passing host suite and 13/13 focused hardware checks at f7102d2. Photos confirm two-line editing, confirmation and live sending, with torch on/off. Optical timing and transfer size remain unmeasured.

- v0.5: add A/B clear-all confirmation to the draft editor only. Preserve text on cancel, preserve input mode when clearing, and never start sending from the clear prompt. The firmware reserves held * for keypad lock (see [keys.h](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/src/app/keys.h) and [app.c](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/src/app/app.c)). New host and hardware checks pending. Persistent messages planned for v0.6; no storage writes introduced.

- v0.5 host portability fix: the maintainer's macOS SDK defines `memset` as a fortified function-like macro. The test API stub now includes the standard `<string.h>` rather than redeclaring `memset`, avoiding the macro collision. Application source, version and strict compiler flags remain unchanged. Maintainer subsequently reported a passing full host regression rerun and all 12 focused hardware checks passed.

## v0.5 validation closeout

At `5da1abf` the maintainer reported the strict host regression suite passed, including confirmed clear-all, nine preset waveforms, custom messages, timing, cancellation, editor lifecycle and display bounds. Focused hardware validation: **12/12 passed**.

| Check | Result |
| --- | --- |
| Build and install v0.5 | PASS |
| About displays v0.5 | PASS |
| A/B CLEAR ALL visible | PASS |
| A/B opens confirmation | PASS |
| EXIT preserves draft | PASS |
| MENU clears entire message | PASS |
| Counter resets to 00/40 | PASS |
| ABC/123 mode retained | PASS |
| Single-character deletion works | PASS |
| New text after clearing | PASS |
| Normal sending works | PASS |
| Normal radio operation after exit | PASS |

These are maintainer-reported tests on the tested radio, not independent hardware verification. Actual optical timing and image transfer size remain unmeasured. At the v0.5 closeout, persistent messages were not yet implemented.

## My Messages (v0.6)

Five slots, up to 40 characters each. Choose a slot with UP/DOWN or 1–5. Empty slots open an Add option; occupied slots offer Send, Edit and Delete. Send always goes through review. Edit uses a separate draft, and saving or deleting requires confirmation. EXIT cancels without altering the stored slot. From a new message's review, A/B opens the slot picker; MENU confirms the selected slot, including an overwrite warning when occupied. A successful save returns to review (not signalling). The original unsaved draft is retained independently of saved-slot editing/sending.

Storage uses `SYS_FEATURE_STORE` revision 1 with an optional revision 2 capacity check, and a fixed 224-byte record (five 41-byte slots, four-byte format marker, 15 reserved bytes). It fits the 256-byte revision 1 allowance. The firmware applies CRC and alternating sectors. Only explicit confirmed changes write; unchanged saves do not write. A refused save leaves the displayed saved record unchanged; wait six seconds and retry or cancel. The firmware rate limits writes to about five seconds (rounded to seconds). No automatic or background writes. Missing API, insufficient capacity or malformed nonzero reads disable saved-message actions; quick and custom sends remain available. A zero-length load is indistinguishable from no record under the API. Deleting/uninstalling the app erases its storage; retention during updates needs testing. Do not use this as the only copy of critical text. See [storage API](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/src/app/appdata.h).

Host tests use a simulated store, cover successful and refused saves, no-op writes, cancel, overwrite, delete, re-entry, saved SOS review, draft independence and invalid records. Maintainer-reported hardware checks confirm saving, editing, deleting, app reopen and power-cycle retention. Update retention remains unverified.

## v0.6 validation closeout

At `a770c98`, the maintainer reported a passing strict host regression suite (including saved slots, persistence simulation, failed writes and invalid records) and **18/18 focused hardware checks passed** on the tested Mini.

| Check | Result |
| --- | --- |
| Build and install v0.6 | PASS |
| About displays v0.6 | PASS |
| Five initially empty slots | PASS |
| Create from empty slot | PASS |
| Save custom message using A/B | PASS |
| Send saved message | PASS |
| Edit saved message | PASS |
| Overwrite confirmation | PASS |
| Cancel overwrite preserves original | PASS |
| Delete confirmation | PASS |
| Cancel deletion preserves original | PASS |
| Delete saved message | PASS |
| Save full 40-character message | PASS |
| Populate all five slots | PASS |
| Retention after app exit/reopen | PASS |
| Retention after radio power cycle | PASS |
| Independent unsaved draft | PASS |
| Normal radio operation after exit | PASS |

These results are maintainer-reported; hardware testing of refused writes or interrupted writes was not reported. Saved-message retention during an application update, compiled transfer size and measured optical pulse timing remain open. No code change in this closeout.

## Settings and repeat (v0.7)

Select Settings (4). UP/DOWN selects a row; MENU cycles its value (or use the numbered shortcuts). Speed options: 5, 8, 10, 12, 15 and 20 WPM. Repeat: once, 2, 3, 5 or continuous. Gap: 3, 5 or 10 seconds of darkness measured from the last mark of one pass to the first mark of the next. Defaults are 8 WPM, once, 5 s. Select Save Settings (4) to apply and persist changes. Reset Defaults (5) stages defaults; save to apply. EXIT discards unsaved settings. With no storage, settings can be applied for the current app session only. Failed writes keep active settings unchanged; wait six seconds and retry. The 224-byte record and storage key are unchanged: four reserved bytes encode settings revision and three indexes. v0.6 records load with defaults; invalid settings fall back to defaults without discarding valid messages.

Dot duration is 1200/WPM milliseconds; all six values divide exactly. Dashes and element/letter/word spacing retain 3/1/3/7 ratios. Sending shows the current character (or SOS element) and per-pass completed-character/element bar, pass count for finite repeats, and a dark-gap countdown. MENU/EXIT stops during marks or gaps; leaving or a full redraw after start fails dark. Continuous mode is explicit and never starts on launch. Use a finite repeat setting for routine use; don't aim the light at eyes or drivers. Actual hardware timing and update retention still need verification. Host tests cover six nominal speeds, every finite repeat count and gap, continuous cancellation, SOS repeats, rollover, settings migration/persistence/refusal and existing functionality. The sending screen caches row text and colour to avoid rewriting unchanged rows at every optical edge. Host tests also assert progress text/bar and gap countdown. Maintainer reported the complete strict host suite passed for this revision.

## v0.7 validation closeout

At `be20e4c`, the maintainer reported a passing strict host regression suite and **23/24 focused hardware checks passed**, with one unconfirmed check and no reported failures.

| Check | Result |
| --- | --- |
| Successfully builds and installs v0.7 | PASS |
| About displays v0.7 | PASS |
| Existing v0.6 saved messages survived update | NOT CONFIRMED |
| Settings menu displays correctly | PASS |
| Default settings are 8 WPM / Once / 5s | PASS |
| All six speed options accessible | PASS |
| All five repeat modes accessible | PASS |
| All three repeat gaps accessible | PASS |
| 5 WPM sends correctly | PASS |
| 20 WPM sends correctly | PASS |
| Finite repeat count works correctly | PASS |
| Continuous repeat works | PASS |
| Repeat countdown displays correctly | PASS |
| Character counter updates correctly | PASS |
| Progress bar updates correctly | PASS |
| Progress resets between repeats | PASS |
| MENU stops during signalling | PASS |
| EXIT stops during repeat gap | PASS |
| Unsaved settings discarded on EXIT | PASS |
| Saved settings survive app reopening | PASS |
| Saved settings survive radio power cycle | PASS |
| Reset defaults works | PASS |
| Resetting settings preserves saved messages | PASS |
| Normal radio operation after exiting | PASS |

These are maintainer-reported results on the tested Mini. Application-update retention is unconfirmed, not a demonstrated failure or success. Physical pulse duration and compiled transfer size remain unmeasured. The next update should be tested with known saved messages and non-default saved settings present beforehand. No application code or version changes in this closeout.

## v0.8 UI polish and audit

Explicit success feedback appears on the destination screen for two seconds (or until the next key): MESSAGE SAVED, MESSAGE DELETED, SETTINGS SAVED, or UNCHANGED when no write was necessary. Session-only settings are labelled SESSION APPLIED. Failed saves never show success. Empty-slot editors show ADD MESSAGE; numeric input displays numeric key hints. Completed sends report pass count. All existing navigation and explicit send confirmation are retained.

Source audit: fixed 224-byte record/key/marker unchanged, existing revision-1 storage limit and settings offsets retained; no new flash writes or APIs. Added explicit rejection of non-terminated maximum-length drafts, size-before-revision API checks and settings validation before starting the torch. Feedback is nonblocking and wrap-safe; no changes to pulse deadlines, stop controls or repeat spacing. Tests extend existing checks to success/no-op/failure feedback, expiry across uptime rollover, all five maximum-length slots, numeric hints and completed-pass display. The supplied v0.6 saved-message photographs showed no obvious clipping. The subsequent validation results below record the compiled transfer size, update behaviour and v0.8 hardware regression. Physical optical pulse measurement is deferred. No independent target build or optical measurement performed.

### Application update retention caveat

Upstream [shelf.c](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/66aade58744e7b35c5bf09799dd537afd798bcf5/src/module/shelf.c) was reviewed: both `put` and streamed `end` install an image in fresh sectors and remove the previous app via `take_out`, which erases the previous app's two data sectors. No data-copy step is visible in these paths. Thus application replacement through these paths is expected to erase saved messages/settings regardless of our unchanged record format. The maintainer subsequently confirmed that updating to v0.8 erased both messages and settings on the tested Mini. Other firmware versions or update paths may behave differently. Copy important messages and note settings externally before updating; use disposable values for the retention check. Persistence across ordinary app reopen and radio power cycling was separately verified by the maintainer. A firmware-side preservation mechanism or an explicit export/import workflow would be required for reliable update retention if the observed path is used. Do not access flash outside the app's documented storage API.

## v0.8 validation results

At `c71278b`, the maintainer reported a passing complete strict host suite and initially 14/16 focused hardware checks passed. The two outstanding power-cycle checks subsequently passed, bringing the final result to **16/16**, with zero reported failures within that checklist.

| Check | Result |
| --- | --- |
| Successfully builds and installs v0.8 | PASS |
| About displays v0.8 | PASS |
| ADD MESSAGE heading for empty slots | PASS |
| EDIT SAVED heading for existing messages | PASS |
| ABC mode displays correct keypad hints | PASS |
| 123 mode displays correct keypad hints | PASS |
| MESSAGE SAVED notification | PASS |
| MESSAGE DELETED notification | PASS |
| SETTINGS SAVED notification | PASS |
| Unchanged settings notification | PASS |
| Notifications disappear automatically | PASS |
| Notifications dismiss when pressing a key | PASS |
| Completed repeat count displays correctly | PASS |
| Saved messages survive radio power cycle | PASS |
| Settings survive radio power cycle | PASS |
| Normal radio operation after exiting | PASS |

- Application update: both messages and settings erased, consistent with the upstream shelf source review. Treat as a documented firmware update limitation; back up text/settings externally before updating.
- Reported application transfer size: **11,684 bytes** (11.41 KiB), 23.8% of the documented 48 KiB big-slot limit; 37,468 bytes nominal headroom. This is transfer size, not measured RAM or stack usage, nor total external-flash allocation.
- Power-cycle retention was confirmed in earlier v0.6/v0.7 tests and reconfirmed in v0.8 for both saved messages and settings. Actual optical pulse timing remains unmeasured. All planned v0.8 functional hardware checks are now complete.

No application code or version changes in this validation record.


## v1.0 final validation results

Validated on UV-5R Mini NRFB V0.05 / HW V1.7,
running Open-UV5R-Mini firmware 1.0.26.

Final application build: `3cd6d4f`.

| Validation | Result |
| --- | --- |
| v0.8 focused hardware checks | 16/16 PASS |
| Initial v1.0 hardware smoke test | 10/10 PASS |
| Final v1.0 refinement checks | 10/10 PASS |
| Final strict C11 host regression suite | PASS |
| Saved messages survive power cycle | PASS |
| Settings survive power cycle | PASS |
| Save remains within Settings | PASS |
| Save feedback and expiry | PASS |
| Production About screen | PASS |
| Web Apps Manager update warning | PASS |
| Final application transfer size | 11,672 bytes |

The final transfer size was confirmed by the installation
confirmation screenshot. Results are maintainer-reported
hardware checks, not independent certification.

Updating from v0.8 to the initial v1.0 candidate erased both
saved messages and settings, reconfirming the known upstream
firmware limitation. A firmware-side preservation request
has been submitted. No fix has been confirmed.

Physical optical pulse timing and RAM/stack usage remain
unmeasured. Host timing results represent simulated nominal
timing, not measured optical output.

Third-party application card artwork is not currently
supported by the upstream Web Apps Manager. The repository
artwork is retained.
