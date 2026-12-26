# VK3LEO UV5R Mini Apps

Independent, open-source radio utilities and applications for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

## Quick Install

<a href="https://megathelegend.github.io/Open-UV5R-Mini/remote.html?add=r33zA/VK3LEO-UV5R-Mini-Apps">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://megathelegend.github.io/Open-UV5R-Mini/img/add-apps-dark.svg">
    <img alt="Add app repository to Open UV-5R Mini" src="https://megathelegend.github.io/Open-UV5R-Mini/img/add-apps-light.svg" width="270" height="66">
  </picture>
</a>

Click the button above to open the Web Apps Manager
and confirm adding the repository.

**Alternatively, copy the stable repository URL:**

```text
https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps
```

1. Open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) using a supported Chromium browser.
2. Open **Radio > App sources** in the new interface, or **Apps from other people** in the older interface.
3. Paste the repository URL and click **Add**.
4. Connect your radio and open the **Apps** tab.
5. Install your chosen application and follow the prompts.
6. Open **MENU > APPS** on your radio.

Back up your radio before installing applications.

## Available Applications

| Application | Version | Status |
| --- | --- | --- |
| [MORSE LIGHT](#morse-light) | 1.1 | Stable |
| [VK HAM REF](#vk-ham-ref) | 0.10 | Development candidate |

---

## MORSE LIGHT

<p align="center">
  <img src="morse-light/morse-light.png" width="150" alt="MORSE LIGHT application icon">
</p>

### Optical Morse Signalling

Send optical Morse code using the UV-5R Mini's built-in flashlight. MORSE LIGHT makes no RF transmission calls and provides ready-to-use messages, custom text and adjustable signalling options.

**Version:** 1.1 — Stable
**Minimum firmware:** Open-UV5R-Mini 1.0.26

**Recommended firmware:** Open-UV5R-Mini 1.0.27
**Licence:** MIT

### Features

- Nine ready-to-use message presets.
- Custom messages up to 40 characters.
- Five persistent personal message slots.
- Six adjustable speeds from 5 to 20 WPM.
- Single, multiple and continuous repeat modes.
- Adjustable repeat gaps.
- Live signalling progress and countdown.
- Persistent settings.
- Explicit send confirmation and stop controls.
- SOS distress prosign with dedicated warning.

**Data retention:** Firmware v1.0.27 resolves the application update storage issue. Users running v1.0.26 should manually back up saved messages and settings before updating. Uninstalling the application erases its stored data.

### Screenshots

| Main Menu | Quick Send | Sending | Settings |
| :---: | :---: | :---: | :---: |
| <img src="morse-light/images/screenshots/01-main-menu.png" width="180" alt="Main Menu"> | <img src="morse-light/images/screenshots/02-quick-send.png" width="180" alt="Quick Send"> | <img src="morse-light/images/screenshots/07-sending.png" width="180" alt="Sending"> | <img src="morse-light/images/screenshots/12-settings-saved.png" width="180" alt="Settings Saved"> |

Actual application screenshots captured during v0.8 and v1.0 hardware testing.

### Documentation and Release

- [GitHub releases](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/releases)
- [Application overview and full screenshot gallery](morse-light/)
- [Illustrated user guide](morse-light/USER-GUIDE.md)
- [v1.1 release notes](morse-light/RELEASE-NOTES-1.1.md)
- [v1.0 release notes](morse-light/RELEASE-NOTES-1.0.md)
- [Technical documentation and validation history](morse-light/README.md#validation-history)

SOS is reserved for genuine distress. Optical signalling is not a substitute for contacting emergency services.

---

## VK HAM REF

### Australian Amateur Radio Reference

A convenient on-radio reference utility for Australian amateur radio operators.

**Version:** 0.10
**Status:** Hardware-tested development candidate; release permissions pending.

### Features

- Australian amateur radio band references.
- UHF CB channel directory.
- Marine VHF channel reference.
- Amateur repeater directories.
- APRS and packet radio references.
- Australian airband directory.
- Amateur satellite reference.
- Phonetic alphabet.

VK HAM REF is not yet available from the stable repository.

[Development documentation](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev/vk-ham-ref)

---

## Updating Applications

1. Connect your radio and open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps).
2. Open the Apps tab and select **Updates**.
3. Choose the application to update and follow the prompts.

The redesigned Web Apps Manager checks repositories
automatically, normally at intervals of at least ten minutes.

The older interface provides a manual **Sync** button.

You only need to add the repository once.
Repository checks do not install updates automatically.

No manual source download or separate build step is required.

## Development

Development branches contain testing versions and are separate from stable releases.

<details>
<summary><strong>Development repository URLs — testing only</strong></summary>

### VK HAM REF

```text
https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev
```

### MORSE LIGHT

```text
https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/morse-light-dev
```

Existing MORSE LIGHT development users can remove the development repository entry and add the stable repository instead.

Do not delete the installed radio application merely to change repository sources.

</details>

### Repository Branches

| Branch | Purpose |
| --- | --- |
| `main` | Stable application releases |
| `dev` | VK HAM REF development and release review |
| `morse-light-dev` | MORSE LIGHT development |

Applications use the [upstream app repository format](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps), with a source file and manifest in each application folder.

### Host Regression Tests

MORSE LIGHT:

```bash
sh tests/morse-light/run.sh
```

VK HAM REF (on the `dev` branch):

```bash
sh tests/run.sh
```

Host tests use an API stub, not the target firmware.

## Licence and Acknowledgements

Original project code: MIT (see [LICENSE](LICENSE)).

Developed by VK3LEO / r33zA with AI assistance.

Thanks to MegaTheLEGEND and the Open-UV5R-Mini contributors for their firmware and application development platform.

No upstream application source is bundled or relicensed. This project is independent of upstream.

**73 de VK3LEO**
