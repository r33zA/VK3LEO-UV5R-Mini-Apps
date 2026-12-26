# VK3LEO UV5R Mini Apps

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

Independent, open-source radio utilities and applications for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

| App | Version | Status |
| --- | --- | --- |
| [VK HAM REF](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev/vk-ham-ref) | 0.10 | Frozen, hardware-tested development candidate; release permissions pending |
| [MORSE LIGHT](morse-light/) | 1.0 | Stable, hardware validated |

MORSE LIGHT v1.0 is our first stable application. VK HAM REF remains on its separate development branch.

## Install apps

1. Save a radio backup, then open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) in a supported Chromium browser.
2. Expand **Apps from other people**.
3. Paste the GitHub repository URL into the box and click **Add**. All discoverable apps on that branch will appear as cards.

   For stable releases, use:

   `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps`

   MORSE LIGHT v1.0 is available from the default branch.

   Development repositories are intended for testing:

   | App | Development repository URL |
   | --- | --- |
   | VK HAM REF | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev` |
   | MORSE LIGHT | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/morse-light-dev` |

   Existing MORSE LIGHT development users can remove the
   development repository entry and add the stable repository.
   Do not delete the installed radio application merely to
   change repository sources.

4. Connect the radio, review the third-party app warning and tick **I understand** if you accept it.
5. Click **Install** on the desired app card and follow the on-screen and radio confirmation prompts. Do not proceed if the build reports errors.
6. After the radio restarts, open **MENU > APPS** and select the installed app.

## Update apps

**Before updating MORSE LIGHT, manually record your saved messages and settings. Application replacement may erase them due to the upstream firmware limitation.**

1. Connect the radio and open the **Apps** page.
2. Expand **Apps from other people** and click **Sync** to check the repositories you have already added.
3. If a newer version is offered, click **Update** on that app's card and follow the prompts.

You only need to add each repository or branch once. **Sync checks for updates; it does not install them automatically.** No manual source download or separate Make an App step is needed for normal repository installation. The Make an App page remains an optional tool for development and manual builds.

## MORSE LIGHT documentation

<p align="center">
  <img src="morse-light/morse-light.png" width="160" alt="MORSE LIGHT application icon">
</p>

- [Application overview and screenshot gallery](morse-light/)
- [User guide](morse-light/USER-GUIDE.md)
- [v1.0 release notes](morse-light/RELEASE-NOTES-1.0.md)
- [Technical documentation and validation history](morse-light/README.md#validation-history)

## Development

- `main`: stable application releases.
- `dev`: VK HAM REF development and release review.
- `morse-light-dev`: MORSE LIGHT development.
- Apps use the [upstream app repository format](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps), with a source file and manifest in each app folder.
- Host tests: on the VK HAM REF branch, run `sh tests/run.sh`; on the MORSE LIGHT branch, run `sh tests/morse-light/run.sh`. Host tests use an API stub, not the target firmware.

## Licence and acknowledgement

Original project code: MIT (see LICENSE). Developed with AI assistance. Uses the documented Open-UV5R-Mini API; thanks to MegaTheLEGEND and contributors. No upstream app source is bundled or relicensed. The project is independent of upstream.
