# VK3LEO UV5R Mini Apps

Independent, open-source radio utilities and applications for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

## Quick Install

<a href="https://megathelegend.github.io/Open-UV5R-Mini/remote.html?add=r33zA/VK3LEO-UV5R-Mini-Apps">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://megathelegend.github.io/Open-UV5R-Mini/img/add-apps-dark.svg">
    <img alt="Add app repository to Open UV-5R Mini" src="https://megathelegend.github.io/Open-UV5R-Mini/img/add-apps-light.svg" width="270" height="66">
  </picture>
</a>

The button opens the web page and asks before it adds this repository. Or add it by hand:

**Use the following repository URL to install stable applications.**

```text
https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps
```

1. Open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) using a supported Chromium browser.
2. Expand **Apps from other people**.
3. Copy and paste the repository URL above.
4. Click **Add**.
5. Connect your radio and install your chosen application.
6. Open **MENU > APPS** on your radio.

Back up your radio before installing applications and review any application-specific warnings.

## Available Applications

| Application | Version | Status |
| --- | --- | --- |
| [MORSE LIGHT](#morse-light) | 1.0 | Stable |
| [VK HAM REF](#vk-ham-ref) | 0.10 | Development candidate |

---

## MORSE LIGHT

<p align="center">
  <img src="morse-light/morse-light.png" width="150" alt="MORSE LIGHT application icon">
</p>

### Optical Morse Signalling

Send optical Morse code using the UV-5R Mini's built-in flashlight. MORSE LIGHT makes no RF transmission calls and provides ready-to-use messages, custom text and adjustable signalling options.

**Version:** 1.0 — Stable
**Minimum firmware:** Open-UV5R-Mini 1.0.26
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

### Screenshots

| Main Menu | Quick Send | Sending | Settings |
| :---: | :---: | :---: | :---: |
| <img src="morse-light/images/screenshots/01-main-menu.png" width="180" alt="Main Menu"> | <img src="morse-light/images/screenshots/02-quick-send.png" width="180" alt="Quick Send"> | <img src="morse-light/images/screenshots/07-sending.png" width="180" alt="Sending"> | <img src="morse-light/images/screenshots/12-settings-saved.png" width="180" alt="Settings Saved"> |

Actual application screenshots captured during v0.8 and v1.0 hardware testing.

### Documentation and Release

- [Download and release information](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/releases/tag/morse-light-v1.0)
- [Application overview and full screenshot gallery](morse-light/)
- [Illustrated user guide](morse-light/USER-GUIDE.md)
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
2. Expand **Apps from other people**.
3. Click **Sync** to check your existing repositories for updates.
4. Review the application-specific warnings.
5. Click **Update** if a newer version is offered.

You only need to add the repository once.

**Sync checks for updates; it does not install them automatically.**

MORSE LIGHT users should review the [data retention warning](#morse-light) before updating.

No manual source download or separate Make an App step is needed for normal repository installation.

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
