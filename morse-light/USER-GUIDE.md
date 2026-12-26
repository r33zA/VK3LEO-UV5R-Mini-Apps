# MORSE LIGHT — User guide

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

This guide describes the functionally validated MORSE LIGHT v1.0.

MORSE LIGHT uses the UV-5R Mini's built-in torch to send optical Morse code. It makes no RF transmit calls. The radio's normal physical PTT controls remain subject to the firmware.

Screenshots show the validated v0.8 and final v1.0 interfaces.

## Install

Requires Open-UV5R-Mini 1.0.26 or later with the documented Light API; persistent storage requires the Store API. Hardware validation was performed on a UV-5R Mini NRFB V0.05 / HW V1.7 running firmware 1.0.26. Other variants have not been independently verified.

1. Back up the radio. Open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) using a supported Chromium browser.
2. Expand **Apps from other people**, add the [stable repository URL](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps) and connect the radio.
3. Select **Install**, follow the prompts, then open **MENU > APPS > MORSE LIGHT** on the radio.
4. For updates, connect and click **Sync**, then **Update** if offered. Write down saved messages and settings before updating: application replacement on the tested firmware erases them.

The default branch is the intended stable installation source once v1.0 is integrated into main.

<p align="center">
  <img src="images/screenshots/14-app-manager-warning.png" width="720" alt="Application update warning">
</p>

## Quick start

<p align="center">
  <img src="images/screenshots/06-confirm-send.png" width="200" alt="Confirm Send">
  <img src="images/screenshots/07-sending.png" width="200" alt="Sending">
  <img src="images/screenshots/08-message-complete.png" width="200" alt="Message Complete">
</p>

1. Select **QUICK SEND** (1).
2. Select **TEST** (8).
3. Check the message, speed and repeat mode.
4. Press **MENU** to begin. Press **MENU** or **EXIT** to stop.
5. From the result, MENU returns to review; EXIT returns to the previous menu.

Point the torch at a safe surface, away from eyes and road users. SOS is reserved for genuine distress; optical signalling is not a substitute for contacting emergency services.

## Main menu

<p align="center">
  <img src="images/screenshots/01-main-menu.png" width="200" alt="Main menu">
  <img src="images/screenshots/02-quick-send.png" width="200" alt="Quick Send">
</p>

| Key | Menu | Purpose |
| --- | --- | --- |
| 1 | QUICK SEND | Nine ready-to-use messages |
| 2 | NEW MESSAGE | Compose up to 40 characters |
| 3 | MY MESSAGES | Five saved personal messages |
| 4 | SETTINGS | Speed, repeats and repeat gap |
| 5 | ABOUT | Version and attribution |

Quick presets: SOS, NEED HELP, I AM OK, WAIT HERE, YES, NO, THANK YOU, TEST, G'DAY MATE.

### SOS distress warning

<p align="center">
  <img src="images/screenshots/10-sos-confirmation.png" width="200" alt="SOS distress warning">
</p>

SOS is reserved for genuine distress. Use TEST for routine testing.

## Compose and save

<p align="center">
  <img src="images/screenshots/03-new-message.png" width="200" alt="New Message">
</p>

Open NEW MESSAGE and enter text with the radio's multi-tap keypad.

| Key | In the editor |
| --- | --- |
| 2–9 | Letters in ABC mode |
| 0 | Space in ABC mode |
| 1 | Punctuation in ABC mode |
| 0–9 | Digits in 123 mode |
| # | Switch ABC / 123 |
| * | Delete the last character |
| UP / DOWN | Change the last character |
| A/B | Clear the draft after confirmation |
| MENU | Review new message or confirm saved-message edit |
| EXIT | Return without sending |

Holding * retains the firmware's keypad-lock behaviour. The editor displays up to 40 characters over two lines. Empty or unsupported text is rejected; surrounding spaces are trimmed and letters are converted to uppercase. Supported punctuation: period, comma, question mark, slash, hyphen, plus, equals, parentheses, colon and apostrophe. Exact text SOS is treated as the single Morse distress prosign.

On the new-message review screen, press A/B to save a copy, select a slot, then confirm with MENU. Saving does not send a message. To send, review and press MENU explicitly.

## My Messages

<p align="center">
  <img src="images/screenshots/04-my-messages.png" width="200" alt="My Messages">
</p>

Choose a slot using UP/DOWN or 1–5. Empty slots offer ADD MESSAGE; occupied slots offer SEND, EDIT and DELETE. SEND opens review, EDIT opens a separate draft, DELETE requires confirmation. Overwriting requires confirmation as well. EXIT cancels a confirmation without modifying the saved record.

The five slots each hold up to 40 characters. A new-message draft is independent of saved-message editing and survives navigation within an app session, but is not itself persistent.

## Settings

<p align="center">
  <img src="images/screenshots/05-settings.png" width="200" alt="Settings">
</p>

Use UP/DOWN to select a row and MENU to cycle its value, or press 1–3. Select SAVE SETTINGS (4) to apply. The confirmation appears within Settings and you remain on that screen. Press EXIT to return to the main menu. RESET DEFAULTS (5) stages the defaults; save to apply. EXIT without saving discards staged changes.

| Setting | Options | Default |
| --- | --- | --- |
| Speed | 5, 8, 10, 12, 15, 20 WPM | 8 WPM |
| Repeat | Once, 2, 3, 5, Continuous | Once |
| Repeat gap | 3, 5, 10 seconds | 5 seconds |

Settings apply to all message types. Continuous mode must be started manually and stopped with MENU or EXIT. Use finite repeats for everyday use. The gap is the dark interval between passes. The display shows the current character or SOS element, progress, repeat count for finite modes and a countdown between passes.

### Settings feedback

<p align="center">
  <img src="images/screenshots/11-settings-unsaved.png" width="200" alt="Unsaved changes">
  <img src="images/screenshots/12-settings-saved.png" width="200" alt="Settings saved">
</p>

Successful saves remain within Settings. Unsaved changes are discarded when leaving without saving. Save confirmation expires after two seconds or on the next key.

## About

<p align="center">
  <img src="images/screenshots/09-about.png" width="200" alt="MORSE LIGHT 1.0 About">
</p>

## Timing reference

Nominal dot = 1200 / WPM milliseconds. Dash = three dots. Element/letter/word gaps = one/three/seven dots.

| WPM | Dot (ms) | Dash (ms) | Letter gap (ms) | Word gap (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 5 | 240 | 720 | 720 | 1680 |
| 8 | 150 | 450 | 450 | 1050 |
| 10 | 120 | 360 | 360 | 840 |
| 12 | 100 | 300 | 300 | 700 |
| 15 | 80 | 240 | 240 | 560 |
| 20 | 60 | 180 | 180 | 420 |

These are nominal values verified in simulated host tests. Cooperative firmware scheduling and display work can extend optical intervals; physical pulse-duration measurement is deferred.

## Storage and troubleshooting

<p align="center">
  <img src="images/screenshots/13-settings-save-failed.png" width="200" alt="Save failed - retry">
</p>

- Messages and settings survive ordinary app reopening and radio power cycles on the tested firmware.
- Application update or deletion can erase saved data. Keep an external copy of important messages and settings. This is a known firmware limitation; an upstream feature request has been submitted by the maintainer.
- SAVE FAILED — RETRY: allow at least six seconds between storage writes and retry or cancel. A failed write does not replace the in-app saved record.
- NO STORAGE API / INVALID SAVED DATA: saved-message actions are unavailable. Settings can be applied for the current session only. Quick and custom messages remain usable if the Light API is available.
- NO LIGHT API / LIGHT API REQUIRED: the torch feature is unavailable; sending is disabled.
- SEND INTERRUPTED: the app stopped as a precaution. Review the message before restarting.
- If the build fails, do not proceed with installation.

See [technical documentation and validation history](README.md) for implementation details. Original code licensed under [MIT](../LICENSE).
