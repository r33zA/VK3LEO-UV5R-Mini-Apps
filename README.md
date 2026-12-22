# VK3LEO UV5R Mini Apps

Independent, open-source radio utilities and applications for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

| App | Version | Status |
| --- | --- | --- |
| [VK HAM REF](vk-ham-ref/) | 0.10 | Development release candidate; host and focused hardware checks passed; release gates open |

No stable app release yet. The [dev branch](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev) contains the current development build.

## Install apps

1. Save a radio backup, then open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) in a supported Chromium browser.
2. Expand **Apps from other people**.
3. Paste the GitHub repository URL into the box and click **Add**. All discoverable apps on that branch will appear as cards.

   For stable releases, use:

   `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps`

   **Currently:** there are no stable releases on the default branch. For development testing, add the relevant branch URL instead:

   | App | Development repository URL |
   | --- | --- |
   | VK HAM REF | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev` |
   | MORSE LIGHT | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/morse-light-dev` |

4. Connect the radio, review the third-party app warning and tick **I understand** if you accept it.
5. Click **Install** on the desired app card and follow the on-screen and radio confirmation prompts. Do not proceed if the build reports errors.
6. After the radio restarts, open **MENU > APPS** and select the installed app.

## Update apps

1. Connect the radio and open the **Apps** page.
2. Expand **Apps from other people** and click **Sync** to check the repositories you have already added.
3. If a newer version is offered, click **Update** on that app's card and follow the prompts.

You only need to add each repository or branch once. **Sync checks for updates; it does not install them automatically.** No manual source download or separate Make an App step is needed for normal repository installation. The Make an App page remains an optional tool for development and manual builds.

This app does not request a fixed module ID. It uses the public UI API, makes no RF or settings calls, and does not replace the upstream HAM REF app. No firmware flash is intended. Save a radio backup first. Versions 0.1 and 0.2 were installed and opened on an NRFB Mini. Version 0.2 EXIT and CB numeric entry were confirmed. Version 0.3 installed and rendered on the NRFB Mini; feedback identified the F-key shortcut issue. Version 0.4 hardware checklist was completed; feedback identified unwanted MENU navigation and cluttered reference pages. Version 0.5 rendered on hardware; MENU and F+UP/DOWN confirmed on 22 December 2026. Version 0.6 was displayed on hardware; comprehensive validation remains open. Version 0.7 installed and the airport directory was reported working on hardware on 22 December 2026; inconsistent numbering identified. Version 0.8 installation and hardware checklist were reported successful by VK3LEO on 22 December 2026. The host C regression suite also compiled and passed on Leo’s Mac on 22 December 2026. Actual vendor build size and release review remain open. Version 0.9 implements audit wording refinements and defensive keypad fixes; the strict C11 host suite, including 20,000 mixed keys, passed on the maintainer's Mac. The maintainer also reported all 22 v0.9 hardware checks passed, including the actual app build and installation. The radio's app list displays +32K for 0.9 (rounded size indicator; exact image and RAM usage remain unmeasured). Version 0.10 removes the selection highlight from read-only reference pages. Its strict C11 host regression suite passed on the maintainer's Mac after the Clang About-version correction; the Web Apps Manager subsequently reported a successful 33,032-byte transfer and restart. All 12 focused v0.10 hardware checks were subsequently reported passed by the maintainer. Data permissions and other release gates remain open.

## Development

- `main`: tested releases.
- `dev`: VK HAM REF development previews, including 0.10 until release review succeeds.
- `morse-light-dev`: independent MORSE LIGHT development.
- Use an app folder containing its source and manifest, following the [upstream app repository format](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps).
- No separate root apps.json is required.
- Host tests on dev: `sh tests/run.sh` (requires a C compiler). This tests UI navigation with an API stub, not the actual radio ABI or vendor compiler.

See [release review](vk-ham-ref/RELEASE-REVIEW.md) for the v1.0 acceptance criteria and outstanding data permissions.

## Licence and acknowledgement

Original project code: MIT (see LICENSE). Third-party reference data is subject to separate rights and source conditions; see [source notices](vk-ham-ref/SOURCE-NOTICES.md) and the [licensing review](vk-ham-ref/LICENSING-REVIEW.md). Developed with AI assistance. Uses the documented Open-UV5R-Mini API; thanks to MegaTheLEGEND and contributors. No upstream app source is bundled or relicensed. The project is independent of upstream.
